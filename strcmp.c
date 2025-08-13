#include <stdio.h>

// strcmparr: return <0 if s<t, 0 if s==t, >0 if s>t
int strcmparr(char *s, char *t)
{
    int i;
    for (i = 0; s[i] == t[i]; i++){
        if (s[i] == '\0'){
            return 0;
        }
    }
    return s[i] - t[i];
}

// strcmpptr: return <0 if s<t, 0 if s==t, >0 if s>t
int strcmpptr(char *s, char *t)
{
    while (*s == *t){
        if (!*s){
            return 0;
        }
        s++;
        t++;
    }
    return *s - *t;
}

/*
int main()
{
    char s[] = "Heklo";
    char t[] = "Hello";
    printf("strcmparr (%s and %s): %d\n", s, t, strcmparr(s, t));
    printf("strcmpptr (%s and %s): %d\n", s, t, strcmpptr(s, t));
    return 0;
}
*/