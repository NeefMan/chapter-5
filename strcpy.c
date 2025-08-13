#include <stdio.h>
#include "strcpy.h"

// strcpyarray: copy string t to string s (array version)
void strcpyarray(char t[], char s[])
{
    int i;
    for (i = 0; (s[i] = t[i]) != '\0'; i++){
        ;
    }
}

// strcpyptr: copy string t to string s (ptr version)
void strcpyptr(char *t, char *s)
{
    while (*s++ = *t++){
        ;
    }
}

int main()
{
    char t[] = "My string\n";
    int tlen = getstrlen(t);
    char s[tlen];
    strcpyptr(t, s);
    printf("t: %s\ns: %s\n", t, s);
    return 0;
}