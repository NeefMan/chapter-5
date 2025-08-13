#include <stdio.h>

/* mystrncpy: copy at most n characters of ct to s. return 
s. Pad with '\0''s if ct has fewer than n characters */
char *mystrncpy(char *s, char *ct, int n)
{
    char *ogs = s;
    for ( ; n > 0; n--, s++){
        if (*ct){
            *s = *ct;
            ct++;
        }else{
            *s = '\0';
        }
    }
    *s = '\0';
    return ogs;
}

int main()
{
    char ct[] = "Hello there";
    int ctlen = sizeof(ct) / sizeof(ct[0]);
    char s[ctlen];
    int maxcpyn = 5;
    printf("ct: %s\ns: %s\n", ct, mystrncpy(s, ct, maxcpyn));
    return 0;
}