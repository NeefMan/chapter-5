#include <stdio.h>
#include <ctype.h>

/* myatoi: convert string to 
integer, pointer version */
int myatoi(char *s)
{
    int sign, n;
    sign = (*s == '-') ? -1 : 1;
    if (*s == '-' || *s == '+'){
        ++s;
    }
    n = 0;
    while (isdigit(*s)){
        n *= 10;
        n += *s - '0';
        s++;
    }
    return n * sign;
}

int main()
{
    char s[] = "+1536";
    printf("%d\n", myatoi(s));
    return 0;
}