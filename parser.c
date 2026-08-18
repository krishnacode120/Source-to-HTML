/* parser.c - State based C source parser */
#include "source2html.h"

static ParserEvent event;
static int pending = EOF;

static const char *keywords[] = {
    "auto", "break", "case", "char", "const", "continue", "default", "do",
    "double", "else", "enum", "extern", "float", "for", "goto", "if",
    "inline", "int", "long", "register", "restrict", "return", "short",
    "signed", "sizeof", "static", "struct", "switch", "typedef", "union",
    "unsigned", "void", "volatile", "while"
};
#define KEYWORD_COUNT (sizeof(keywords)/sizeof(keywords[0]))

int is_keyword(const char *s)
{
    size_t i;

    for (i = 0; i < KEYWORD_COUNT; i++) {
        if (!strcmp(s, keywords[i])) {
            return 1;
        }
    }

    return 0;
}

static int getc2(FILE *fp)
{
    if (pending != EOF) {
        int c = pending;
        pending = EOF;
        return c;
    }

    return fgetc(fp);
}

static void ungetc2(int c)
{
    if (c != EOF) {
        pending = c;
    }
}

static void set_event(EventType t, const char *s)
{
    event.type = t;
    strncpy(event.data, s, MAX_EVENT_DATA - 1);
    event.data[MAX_EVENT_DATA - 1] = 0;
}

static void append_char(char *b, int *i, int c)
{
    if (*i < MAX_EVENT_DATA - 1) {
        b[(*i)++] = (char)c;
    }
}

static int idstart(int c)
{
    return isalpha((unsigned char)c) || c == '_';
}

static int idpart(int c)
{
    return isalnum((unsigned char)c) || c == '_';
}

static int opstart(int c)
{
    return strchr("+-*/%=<>!&|^~?:.", c) != NULL;
}

static ParserEvent *word(FILE *fp, int first)
{
    char b[MAX_EVENT_DATA];
    int i = 0;
    int c;

    append_char(b, &i, first);
    while ((c = getc2(fp)) != EOF && idpart(c)) {
        append_char(b, &i, c);
    }
    ungetc2(c);

    b[i] = 0;
    set_event(is_keyword(b) ? EVENT_KEYWORD : EVENT_IDENTIFIER, b);
    return &event;
}

static ParserEvent *number(FILE *fp, int first)
{
    char b[MAX_EVENT_DATA];
    int i = 0;
    int c;
    int previous = first;

    append_char(b, &i, first);
    while ((c = getc2(fp)) != EOF) {
        if (isalnum((unsigned char)c) || c == '.') {
            append_char(b, &i, c);
        } else if ((c == '+' || c == '-') &&
                   (previous == 'e' || previous == 'E' ||
                    previous == 'p' || previous == 'P')) {
            append_char(b, &i, c);
        } else {
            ungetc2(c);
            break;
        }
        previous = c;
    }

    b[i] = 0;
    set_event(EVENT_NUMBER, b);
    return &event;
}

static ParserEvent *quoted(FILE *fp, int quote, EventType type)
{
    char b[MAX_EVENT_DATA];
    int i = 0;
    int c;

    append_char(b, &i, quote);
    while ((c = getc2(fp)) != EOF) {
        append_char(b, &i, c);
        if (c == '\\') {
            c = getc2(fp);
            if (c == EOF) {
                break;
            }
            append_char(b, &i, c);
        } else if (c == quote || c == '\n') {
            break;
        }
    }

    b[i] = 0;
    set_event(type, b);
    return &event;
}

static ParserEvent *comment(FILE *fp, int second)
{
    char b[MAX_EVENT_DATA];
    int i = 0;
    int c;
    int prev = 0;

    append_char(b, &i, '/');
    append_char(b, &i, second);
    if (second == '/') {
        while ((c = getc2(fp)) != EOF && c != '\n') {
            append_char(b, &i, c);
        }
        ungetc2(c);
    } else {
        while ((c = getc2(fp)) != EOF) {
            append_char(b, &i, c);
            if (prev == '*' && c == '/') {
                break;
            }
            prev = c;
        }
    }

    b[i] = 0;
    set_event(second == '/' ? EVENT_SINGLE_LINE_COMMENT : EVENT_MULTI_LINE_COMMENT, b);
    return &event;
}

static ParserEvent *preprocessor(FILE *fp)
{
    char b[MAX_EVENT_DATA];
    int i = 0;
    int c;

    append_char(b, &i, '#');
    while ((c = getc2(fp)) != EOF && c != '\n') {
        append_char(b, &i, c);
    }
    ungetc2(c);

    b[i] = 0;
    set_event(EVENT_PREPROCESSOR, b);
    return &event;
}

static ParserEvent *oper(FILE *fp, int first)
{
    char b[8];
    int i = 0;
    int c;

    b[i++] = (char)first;
    c = getc2(fp);
    if ((first == '+' && (c == '+' || c == '=')) ||
        (first == '-' && (c == '-' || c == '=')) ||
        (first == '=' && c == '=') ||
        (first == '!' && c == '=') ||
        (first == '<' && (c == '=' || c == '<')) ||
        (first == '>' && (c == '=' || c == '>')) ||
        (first == '&' && c == '&') ||
        (first == '|' && c == '|')) {
        b[i++] = (char)c;
    } else {
        ungetc2(c);
    }
    b[i] = 0;

    set_event(EVENT_OPERATOR, b);
    return &event;
}

ParserEvent *get_parser_event(FILE *fp)
{
    int c;
    int n;

    while (1) {
        c = getc2(fp);
        if (c == EOF) {
            set_event(EVENT_EOF, "");
            return &event;
        }
        if (c == '#') {
            return preprocessor(fp);
        }
        if (c == '/') {
            n = getc2(fp);
            if (n == '/' || n == '*') {
                return comment(fp, n);
            }
            ungetc2(n);
            return oper(fp, '/');
        }
        if (c == '"') {
            return quoted(fp, c, EVENT_STRING);
        }
        if (c == '\'') {
            return quoted(fp, c, EVENT_CHARACTER);
        }
        if (idstart(c)) {
            return word(fp, c);
        }
        if (isdigit((unsigned char)c)) {
            return number(fp, c);
        }
        if (opstart(c)) {
            return oper(fp, c);
        }

        {
            char b[2] = {(char)c, 0};
            set_event(EVENT_TEXT, b);
            return &event;
        }
    }
}
