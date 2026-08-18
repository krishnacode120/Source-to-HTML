/* utils.c - HTML escaping utility */
#include "source2html.h"
void escape_html(FILE *fp,const char *s){while(*s){switch(*s){case '&':fputs("&amp;",fp);break;case '<':fputs("&lt;",fp);break;case '>':fputs("&gt;",fp);break;case '"':fputs("&quot;",fp);break;default:fputc(*s,fp);}s++;}}
