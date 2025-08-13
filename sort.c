#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAXLINES 5000
#define MAXLEN 1000

char *lineptr[MAXLINES];
int numeric = 0;
int reverse = 0;
int fold = 0;

void q_sort(void *v[], int left, int right, int (*comp)(void *, void *));
int cmp(char *s1, char *s2);
int get_line(char *line, int maxlen);
int readlines(char *v[], int maxlines);
void writelines(char *v[], int nlines);
int numcmp(char *, char *);
void stringToLower(char *str);

int main(int argc, char *argv[])
{
    int nlines, c;

    while (--argc > 0 && **(++argv) == '-'){
        while (c = *++*argv){
            switch (c){
                case 'n': /*enable numeric sort*/
                    numeric = 1;
                    break;
                case 'r': /*enable reverse order sort*/
                    reverse = 1;
                    break;
                case 'f': /*fold (ignore) upper and lower case*/
                    fold = 1;
                    break;
                default:
                    printf("find: illegal option %c\n", c);
                    return 1;
            }
        }
    }

    if ((nlines = readlines(lineptr, MAXLINES)) >= 0){
        q_sort((void **) lineptr, 0, nlines-1, (int (*)(void*,void*))cmp);
        writelines(lineptr, nlines);
        return 0;
    }else{
        printf("input too big to sort\n");
        return 1;
    }
}

int cmp(char *s1, char *s2)
{
    int result;
    if (numeric){
        result = numcmp(s1, s2);
    }else{
        if (fold){
            stringToLower(s1);
            stringToLower(s2);
        }
        result = strcmp(s1, s2);
    }
    return (reverse ? -result : result);
}

void stringToLower(char *str)
{
    if (str == NULL) {
        return;
    }

    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int numcmp(char *s1, char *s2)
{
    double v1, v2;

    v1 = atof(s1);
    v2 = atof(s2);
    if (v1 < v2){
        return -1;
    }else if (v1 > v2){
        return 1;
    }else{
        return 0;
    }
}

void swap(void *v[], int i, int j)
{
    void *temp = v[i];
    v[i] = v[j];
    v[j] = temp;
}

void q_sort(void *v[], int left, int right, int (*comp)(void *, void *))
{
    int i, last;
    
    if (left >= right){
        return;
    }
    swap(v, left, (left + right) / 2);
    last = left;
    for (i = left + 1; i <= right; i++){
        if ((*comp)(v[i], v[left]) < 0) {
        swap(v, ++last, i);
        }
    }
    swap(v, left, last);
    q_sort(v, left, last - 1, comp);
    q_sort(v, last + 1, right, comp);
}

int get_line(char *line, int maxlen)
{
    int c, n;
    for (n = 0; (c = getchar()) != '\n' && c != EOF && n < maxlen; n++){
        *line = c;
        ++line;
    }
    *line = '\0';
    return n;
}

int readlines(char *v[], int maxlines)
{
    int length, n;
    char line[MAXLEN], *p;
    n = 0;
    while ((length = get_line(line, MAXLEN)) > 0){
        if ((p = malloc(length + 1)) == NULL){
            printf("error: not enough space to allocate for line\n");
            return -1;
        }else{
            strcpy(p, line);
            v[n++] = p;
        }
    }
    return n;
}

void writelines(char *v[], int nlines)
{
    int i;
    for (i = 0; i < nlines; i++){
        printf(" %s ", v[i]);
    }
    printf("\n");
}