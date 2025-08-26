#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "io.h"

void writelines(const char *v[], int nlines)
{
    int i;
    printf("\n");
    for (i = 0; i < nlines; i++){
        printf("%s\n", v[i]);
    }
}

int get_line(char *line, int maxlen)
{
    int c, n;
    for (n = 0; (c = getchar()) != '\n' && c != EOF && n < maxlen; n++){
        *line = c;
        ++line;
    }
    *line = '\0';
    return n;
}

int readlines(char *v[], int nlines, int maxlen)
{
    int length, n;
    char line[maxlen], *p;
    n = 0;
    while ((length = get_line(line, maxlen)) > 0){
        if ((p = malloc(length + 1)) == NULL){
            printf("error: not enough space to allocate for line\n");
            return -1;
        }else{
            strcpy(p, line);
            v[n++] = p;
        }
    }
    return n;
}