#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "ev.h"
#include "s2h_c.h"

// html_begins: writes the opening HTML tags to the destination file
void html_begins(FILE * dest, int type){
    // adding starting html tags
    fprintf(dest, "<!DOCTYPE html>\n");
    fprintf(dest, "<html lang=\"en-US\">\n");
    fprintf(dest, "<head>\n");
    fprintf(dest, "<title>%s</title>\n", "code2html");
    fprintf(dest, "<meta charset=\"UTF-8\">\n");
    fprintf(dest, "<link rel=\"stylesheet\" href=\"styles.css\">\n");
    fprintf(dest, "</head>\n");
    fprintf(dest, "<body style=\"background-color:#1e1e1e;\">\n");
    fprintf(dest, "<pre style=\"color:#d4d4d4;\">\n");
}

void html_end(FILE * dest, int type){
    // adding closing html tags
    fprintf(dest, "</pre>\n");
    fprintf(dest, "</body>\n");
    fprintf(dest, "</html>\n");
}

void source_to_html(FILE * fp, event * ev){
    // process the event and write corresponding HTML to dest
    switch(ev->type){
        case EVENT_PREPROCESSOR_DIRECTIVE:
            // Just the # symbol
            fprintf(fp,"<span class=\"preprocess_dir\">%s</span>",ev->data);
            break;
        case EVENT_PREPROCESSOR_KEYWORD:
            // Keywords like include, define, etc.
            fprintf(fp,"<span class=\"preprocess_keyword\">%s</span>",ev->data);
            break;
        case EVENT_MULTI_LINE_COMMENT:
        case EVENT_SINGLE_LINE_COMMENT:
            fprintf(fp,"<span class=\"comment\">%s</span>",ev->data);
            break;
        case EVENT_STRING:
            fprintf(fp,"<span class=\"string\">%s</span>",ev->data);
            break;
        case EVENT_HEADER_FILE:
            /* write to html - escape < and > */
            fprintf(fp,"<span class=\"header_file\">");
            for(int i = 0; i < ev->size; i++){
                if(ev->data[i] == '<')
                    fprintf(fp, "&lt;");
                else if(ev->data[i] == '>')
                    fprintf(fp, "&gt;");
                else
                    fprintf(fp, "%c", ev->data[i]);
            }
            fprintf(fp,"</span>");
            break;
        case EVENT_OPERATOR:
            fprintf(fp,"<span class=\"operator\">%s</span>",ev->data);
            break;
        case EVENT_IDENTIFIER:
            // Identifiers like macro names, function names, variables
            fprintf(fp,"<span class=\"identifier\">%s</span>",ev->data);
            break;
        case EVENT_REGULAR_EXP:
        case EVENT_EOF :
            fprintf(fp,"%s",ev->data);
            break;
        case EVENT_NUMERIC_CONSTANT:
            fprintf(fp,"<span class=\"numeric_constant\">%s</span>",ev->data);
            break;
        case EVENT_RESERVE_KEYWORD:
            if(ev->property == RES_KEY_DATA)
            {
                fprintf(fp,"<span class=\"reserved_key1\">%s</span>",ev->data);
            }
            else
            {
                fprintf(fp,"<span class=\"reserved_key2\">%s</span>",ev->data);
            }
            break;
        case EVENT_ASCII_CHAR:
            fprintf(fp,"<span class=\"ascii_char\">%s</span>",ev->data);
            break;
        default :
            printf("Unknown event type: %d\n", ev->type);
            break;
    }
}