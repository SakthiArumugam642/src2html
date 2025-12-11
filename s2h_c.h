#pragma once
#define HTML_OPEN 1
#define HTML_CLOSE 0

void html_begins(FILE * dest, int type);
void html_end(FILE * dest, int type);
void source_to_html(FILE * dest, event * ev);