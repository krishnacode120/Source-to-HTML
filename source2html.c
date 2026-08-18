/* source2html.c - HTML generation */
#include "source2html.h"
void html_begin(FILE *fp){fputs("<!DOCTYPE html>\n<html>\n<head>\n<meta charset=\"UTF-8\">\n<title>Source Code</title>\n<link rel=\"stylesheet\" href=\"styles.css\">\n</head>\n<body>\n<pre class=\"source-code\">\n",fp);}
void html_end(FILE *fp){fputs("</pre>\n</body>\n</html>\n",fp);}
static const char *cls(EventType t){switch(t){case EVENT_SINGLE_LINE_COMMENT:case EVENT_MULTI_LINE_COMMENT:return "comment";case EVENT_PREPROCESSOR:return "preprocessor";case EVENT_KEYWORD:return "keyword";case EVENT_IDENTIFIER:return "identifier";case EVENT_NUMBER:return "number";case EVENT_STRING:case EVENT_CHARACTER:return "string";case EVENT_OPERATOR:return "operator";default:return NULL;}}
void source_to_html(FILE *fp,const ParserEvent *e){const char *c;if(e->type==EVENT_EOF)return;c=cls(e->type);if(!c){escape_html(fp,e->data);return;}fprintf(fp,"<span class=\"%s\">",c);escape_html(fp,e->data);fputs("</span>",fp);}
