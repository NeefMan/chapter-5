#include <stdio.h>
#include <string.h>

#define MAXLINES 5000 /* max #lines to be sorted */

char *lineptr[MAXLINES]; /* pointers to text lines */

int readlines(char *lineptr[], int nlines);
void writelines(char *lineptr[], int nlines);

//void qsort(char *lineptr[], int left, int right);
void swap(char *string, char *x, char *y);

void swap(char *string, char *x, char *y)
{
    int temp = *x;
    *x = *y;
    *y = temp;
}

void qsort(char *string, char *left, char *right)
{
    if (right <= left){
        return;
    }

    char *cur, *last, *pivot;
    last = left;
    pivot = left + ((right - left) / 2);

    swap(string, left, pivot);
    for (cur = left + 1; cur <= right; cur++){
        if (*cur < *left){
            swap(string, ++last, cur);
        }
    }
    swap(string, left, last);
    qsort(string, left, last - 1);
    qsort(string, last + 1, right);
}

int main()
{
    char string[] = "5749321";
    char *left, *right;
    left = string;
    right = string + 6;
    qsort(string, left, right);
    printf("%s\n", string);
    return 0;
}

#define MAXLEN 1000 /* max length of any input line */

int get_line(char *, int);
char *alloc(int);

int readlines(char *lineptr[], int maxlines)
{

}

void writelines(char *lineptr[], int nlines)
{

}

#define ALLOCSIZE 10000 /* size of available space */

static char allocbuf[ALLOCSIZE]; /* storage for alloc */
static char *allocp = allocbuf; /* next free position */

char *alloc(int n) /* return pointer to n characters */
{
    if (allocbuf + ALLOCSIZE - allocp >= n){
        allocp += n;
        return allocp - n;
    }else{
        return NULL;
    }
}