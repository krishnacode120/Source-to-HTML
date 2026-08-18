#ifndef SOURCE2HTML_H
#define SOURCE2HTML_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX_EVENT_DATA 4096
typedef enum { STATE_IDLE, STATE_SINGLE_LINE_COMMENT, STATE_MULTI_LINE_COMMENT, STATE_PREPROCESSOR, STATE_STRING, STATE_CHARACTER } ParserState;
typedef enum { EVENT_EOF, EVENT_TEXT, EVENT_SINGLE_LINE_COMMENT, EVENT_MULTI_LINE_COMMENT, EVENT_PREPROCESSOR, EVENT_KEYWORD, EVENT_IDENTIFIER, EVENT_NUMBER, EVENT_STRING, EVENT_CHARACTER, EVENT_OPERATOR } EventType;
typedef struct { EventType type; char data[MAX_EVENT_DATA]; } ParserEvent;
void html_begin(FILE *fp); void html_end(FILE *fp); void source_to_html(FILE *fp,const ParserEvent *event); ParserEvent *get_parser_event(FILE *fp); int is_keyword(const char *s); void escape_html(FILE *fp,const char *s);
#endif
