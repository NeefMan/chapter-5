#include <ctype.h>

void skipblanks(char **s)
{
    while (**s == ' ' || **s == '\t'){
        (*s)++;
    }
}

void directoryskip(char **s)
{
    while (**s && **s != ' ' && !isalnum((unsigned char)**s)){
        (*s)++;
    }
}

void fieldincrement(int fieldn, char **s)
{
    skipblanks(s);
    char **last = s;
    while (fieldn > 1 && **s){
        (*s)++;
        if (**s == '\t' || **s == ' '){
            skipblanks(s);
            fieldn--;
        }
    }
}