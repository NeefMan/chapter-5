#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAXLINES 5000
#define MAXLEN 1000

char *lineptr[MAXLINES];

int readlines(char *lineptr[], int nlines);
void writelines(char *lineptr[], int nlines);
void myqsort(char *lineptr[], int left, int right);
int mygetline(char *line, int maxlen);

int main()
{
    int nlines = readlines(lineptr, MAXLINES);
    printf("Before: ");
    writelines(lineptr, nlines);
    myqsort(lineptr, 0, nlines - 1);
    printf("After: ");
    writelines(lineptr, nlines);
    return 0;
}

int readlines(char *lineptr[], int maxlines)
{
    int length, n;
    char line[MAXLEN], *p;
    n = 0;
    while ((length = mygetline(line, MAXLEN)) > 0){
        if ((p = malloc(length + 1)) == NULL){
            printf("error: not enough space to allocate for line\n");
            return -1;
        }else{
            strcpy(p, line);
            lineptr[n++] = p;
        }
    }
    return n;
}

void writelines(char *lineptr[], int nlines)
{
    int i;
    for (i = 0; i < nlines; i++){
        printf(" %s ", lineptr[i]);
    }
    printf("\n");
}

void swap(char *lineptr[], int i, int j)
{
    char *temp = lineptr[i];
    lineptr[i] = lineptr[j];
    lineptr[j] = temp;
}

void myqsort(char *lineptr[], int left, int right)
{
    if (left >= right){
        return;
    }
    swap(lineptr, left, (left + right) / 2);
    int last, i;
    last = left;
    for (i = left + 1; i <= right; i++){
        if (strcmp(lineptr[i], lineptr[left]) < 0){
            swap(lineptr, ++last, i);
        }
    }
    swap(lineptr, last, left);
    myqsort(lineptr, left, last - 1);
    myqsort(lineptr, last + 1, right);
}

int mygetline(char *line, int maxlen)
{
    int c, n;
    for (n = 0; (c = getchar()) != '\n' && c != EOF && n < maxlen; n++){
        *line = c;
        ++line;
    }
    *line = '\0';
    return n;
}