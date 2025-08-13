#include <stdio.h>

/* reverse string in place */
void reverse(char *left)
{
    char *right = left;
    int temp;
    while (*right){
        right++;
    }
    right--;
    while (right > left){
        temp = *left;
        *left = *right;
        *right = temp;
        left++;
        right--;
    }
}

/* myitoa: convert int to string */
void myitoa(int n, char *s)
{
    int sign;
    char *ogs = s;
    if ((sign = n) < 0){
        n = -n;
    }
    while (n > 0){
        *s++ = n % 10 + '0';
        n /= 10;
    }
    if (sign < 0){
        *s++ = '-';
    }
    *s = '\0';
    reverse(ogs);
}

int main()
{
    int n = 0;
    char s[100];
    myitoa(n, s);
    printf("%s\n", s);
    return 0;
}