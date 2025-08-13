#include <stdio.h>

/* getline: read a line into s, return length */
int getline(char *s, int lim)
{
    char *ogs = s;
    int c;
    while (lim-- > 0 && (c = getchar()) != EOF && c != '\n'){
        *s++ = c;
    }
    if (c == '\n'){
        *s++ = c;
    }
    *s = '\0';
    return s - ogs;
}

#define MAXLINE 1000
int main()
{
    char s[MAXLINE];
    int linelength;
    while ((linelength = mygetline(s, MAXLINE)) > 0){
        printf("%d, %s", linelength, s);
    }
    return 0;
}