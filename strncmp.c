#include <stdio.h>

/* compare at most n characters of string cs to string 
ct; return <0 if cs<ct, 0 if cs==ct, or >0 if cs>ct. */
int mystrncmp(char *cs, char *ct, int n)
{
    while (n && *cs == *ct){
        if (!*ct){
            return 0;
        }
        cs++;
        ct++;
        n--;
    }
    if (!n){
        return 0;
    }
    return *cs - *ct;
}

int main()
{
    char s[] = "Heklo";
    char t[] = "Hello";
    printf("strncmp (%s and %s): %d\n", s, t, mystrncmp(s, t, 3));
    return 0;
}