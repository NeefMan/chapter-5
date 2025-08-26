#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#include "io.h"
#include "quicksort.h"

#define MAX_INPUT_LINES 5000
#define MAX_INPUT_LINE_LENGTH 1000

static char *lineptr[MAX_INPUT_LINES];
int is_numeric = 0;
int is_reverse = 0;
int is_ignore = 0;
int is_directory = 0;
int is_field = 0;
int fieldn = 1;

/*sort input lines*/
int main(int argc, char *argv[])
{
    int nlines, c;
    
    while (--argc > 0 && **++argv == '-'){
        while (c = *++*argv){
            switch (c){
            case 'h':
                printf("Ethan's grep:\n\n");
                printf("-h\tdisplay help message\n");
                printf("-n\tenable numeric sort\n");
                printf("-r\tenable reverse order sort\n");
                printf("-i\tenable ignore case sort\n");
                printf("-d\tenable directory sort (only letters numbers and blanks)\n");
                return 0;
            case 'n':
                is_numeric = 1;
                break;
            case 'r':
                is_reverse = 1;
                break;
            case 'i':
                is_ignore = 1;
                break;
            case 'd':
                is_directory = 1;
                break;
            case 'f':
                is_field = 1;
                fieldn = atoi(++*argv);
                break;
            default:
                printf("illegal option: %c\n", c);
                return 1;
            }
        }
    }
    if ((nlines = readlines(lineptr, MAX_INPUT_LINES, MAX_INPUT_LINE_LENGTH)) >= 0){
        q_sort((void **)lineptr, 0, nlines-1);
        writelines((const char **)lineptr, nlines);
        return 0;
    }else{
        printf("input too big to sort\n");
        return 1;
    }
}