#include <ctype.h>
#include <stdio.h>

int getch(void);
void ungetch(int c);

// getint: get next integer from input into *pn
int getint(int *pn)
{
    int c, sign, nc;
    while (isspace(c = getch())){
        ;
    }
    if (!isdigit(c) && c != EOF && c != '+' && c != '-'){
        ungetch(c); // It is not a number
        return 0;
    }
    sign = (c == '-') ? -1 : 1;
    if (c == '-' || c == '+'){
        if (!isdigit(nc = getch())){
            ungetch(nc);
            ungetch(c);
            return 0; // NAN
        }
        c = nc;
    }
    for (*pn = 0; isdigit(c); c = getch()){
        *pn = *pn * 10 + (c - '0');
    }
    *pn *= sign;
    if (c != EOF){
        ungetch(c);
    }
    return c;
}

double getfloat(double *pn)
{
    int c, sign, nc, int_por, scale;
    
    while (isspace(c = getch())){
        ;
    }

    if (!isdigit(c) && c != EOF && c != '+' && c != '-'){
        ungetch(c); // Not a number
        return 0;
    }

    sign = (c == '-') ? -1 : 1;

    if (c == '-' || c == '+'){
        if (!isdigit(nc = getch())){
            ungetch(nc);
            ungetch(c);
            return 0; // NAN
        }
        c = nc;
    }

    int_por = 0;
    for (int_por = 0; isdigit(c); c = getch()){
        int_por = int_por * 10 + (c - '0');
    }

    if (c == '.'){
        c = getch();
    }

    scale = 1;
    for (*pn = 0, scale = 1; isdigit(c); c = getch()){
        *pn = *pn * 10 + (c - '0');
        scale *= 10;
    }

    *pn = int_por + *pn / scale;
    *pn *= sign;

    if (c != EOF){
        ungetch(c);
    }
    
    return c;
}

/*Return code for: 
NAN is 0
EOF is -1
Number is any positive number*/

int main() {
    int ret;
    double n;

    while ((ret = getfloat(&n)) > 0){
        printf("\nRead number: %.5f\n", n);
    }
    printf("EOF");
    
    return 0;
}

/*int main() {
    int n, ret;

    while ((ret = getint(&n)) > 0){
        printf("\nRead number: %d\n", n);
    }
    printf("EOF");
    
    return 0;
}*/