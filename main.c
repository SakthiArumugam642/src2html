#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "ev.h"
#include "s2h_c.h"

int main(int argc,char * argv[]){
    FILE * src, * dest;
    event * ev;
    char dest_file[100];
    if(argc < 2){
        printf("Error: No source file provided.\nFormat: ./a.out abc.c\n");
        return 1;
    }
    // open source file
    if((src = fopen(argv[1],"r")) == NULL){
        printf("Error: Cannot open source file %s\n", argv[1]);
        return 1;
    }
    // for output file name
    if(argc>2){
        sprintf(dest_file,"%s.html",argv[2]);
    }else{
        sprintf(dest_file,"%s.html",argv[1]);
    }
    //open destination file
    if((dest = fopen(dest_file,"w")) == NULL){
        printf("Error: Cannot open destination file %s\n", dest_file);
        fclose(src);
        return 1;
    }
    
    // write html starting tags
    html_begins(dest,HTML_OPEN);

    // process source file and write to destination file with html tags
    while(1){
        ev = get_parser_event(src); // getting event from source file
        if(ev && ev->type == EVENT_EOF) {
            break;
        }
        if(ev) {
            source_to_html(dest,ev); // calling source file to add html tags
        }
    }

    // write html closing tags
    html_end(dest,HTML_CLOSE);

    printf("Successfully converted %s to %s\n",argv[1],dest_file);
    fclose(src);
    fclose(dest);
    return 0;
}