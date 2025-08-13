#include <stdio.h>

/* concatenate at most n characters of string 
ct to string s, terminate s with '\0'; return s */
char *mystrncat(char *s, char *ct, int n)
{
    char *ogs = s;
    while (*s){
        s++;
    }
    while (*ct && n-- > 0){
        *s = *ct;
        ct++;
        s++;
    }
    *s = '\0';
    return ogs;
}

#define ARRAYLENGTH 20
int main()
{
    char s[ARRAYLENGTH] = "Hello";
    char ct[] = " there friend!";
    int n = 5;
    printf("s: %s\nct: %s\n", s, ct);
    mystrncat(s, ct, n);
    printf("new s: %s", s);
    return 0;
}