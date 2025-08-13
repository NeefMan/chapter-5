#include <stdio.h>
#include "strcpy.h"

/* strcat: copy t onto the end of s. return 0 for 
success, -1 for destination buffer size error*/
int my_strcat(char *s, char *t, int s_size)
{
    int s_len = getstrlen(s);
    int t_len = getstrlen(t);
    if (s_len + t_len >= s_size){
        printf("Error: destination buffer not large enough.\n");
        return -1;
    }

    s += s_len;
    while(*s++ = *t++){
        ;
    }
    return 0;
}

#define ARRAYSIZE 13
int main()
{
    char s[ARRAYSIZE] = "Hello";
    char t[] = " there!";
    printf("s: %s\nt: %s\n", s, t);
    int result = my_strcat(s, t, ARRAYSIZE);
    printf("New s: %s\nresult: %d\n", s, result);
    return 0;
}