#include <stdio.h>

int getstrlen(char *string)
{
    char *p = string;
    while(*p){
        p++;
    }
    return p - string;
}

/*
int main()
{
    char str[] = "\nTesting-123";
    printf("Length of string: %d", getstrlen(str));
    printf("\n%s", str);
    return 0;
}
*/