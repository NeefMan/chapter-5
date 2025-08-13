#include <stdio.h>
#include "strend.h"

/* mystrend: returns 0 if the string t occurs at 
the end of the string s, and 1 otherwise. */
int mystrend(char *s, char *t)
{
    for ( ; *s; s++){
        if (strcmpptr(s, t) == 0){
            return 0;
        }
    }
    return 1;
}

int main()
{
    char s[] = "Hello there man dude";
    char t[] = "there man dude";
    printf("%d\n", mystrend(s, t));
    return 0;
}