#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAXLINES 5000
#define MAXLEN 1000
#define NUMERIC 1
#define REVERSE 2
#define IGNORE 4
#define DIRECTORY 8

char *lineptr[MAXLINES];
int option = 0;

int readlines(char *v[], int nlines, int maxlen);
void writelines(const char *v[], int nlines);
int get_line(char *line, int maxlen);

void q_sort(void *v[], int left, int right, int (*comp)(void *, void *));
void swap(void *v[], int i, int j);
int numcmp(const char *, const char *);
int str_cmp(const char *, const char *, int directory, int ignore);
const char *directoryskip(const char *s);
int cmpwrapper(const char *s1, const char *s2);

/*sort input lines*/
int main(int argc, char *argv[])
{
    int nlines, c, (*comp)(void *, void *);
    
    while (--argc > 0 && **++argv == '-'){
        while (c = *++*argv){
            switch (c){
            case 'h':
                printf("Ethan's grep:\n\n");
                printf("-h\tdisplay help message\n");
                printf("-n\tenable numeric sort\n");
                printf("-r\tenable reverse order sort\n");
                printf("-i\tenable ignore case sort\n");
                printf("-d\tenable directory sort (only letters numbers and blanks)\n");
                return 0;
            case 'n':
                option |= NUMERIC;
                break;
            case 'r':
                option |= REVERSE;
                break;
            case 'i':
                option |= IGNORE;
                break;
            case 'd':
                option |= DIRECTORY;
                break;
            default:
                printf("illegal option: %c\n", c);
                return 1;
            }
        }
    }
    comp = (int(*)(void *, void *))cmpwrapper;
    if ((nlines = readlines(lineptr, MAXLINES, MAXLEN)) >= 0){
        q_sort((void **)lineptr, 0, nlines-1, comp);
        writelines((const char **)lineptr, nlines);
        return 0;
    }else{
        printf("input too big to sort\n");
        return 1;
    }
}

int cmpwrapper(const char *s1, const char *s2)
{
    int reverse, ignore, directory, result;
    reverse = option & REVERSE ? -1 : 1;
    ignore = option & IGNORE ? 1 : 0;
    directory = option & DIRECTORY ? 1 : 0;
    
    if (option & NUMERIC){
        result = numcmp(s1, s2);
    }else{
        result = str_cmp(s1, s2, directory, ignore);
    }
    return reverse * result;
}

int str_cmp(const char *s1, const char *s2, int directory, int ignore)
{
    unsigned char c1, c2;
    if (directory){
        s1 = directoryskip(s1);
        s2 = directoryskip(s2);
    }
    while (ignore 
        ? (c1 = tolower((unsigned char)*s1)) == (c2 = tolower((unsigned char)*s2)) 
        : (c1 = *s1) == (c2 = *s2)){
        if (!c1){
            return 0;
        }
        s1++;
        s2++;
        if (directory){
            s1 = directoryskip(s1);
            s2 = directoryskip(s2);
        }
    }
    return c1 - c2;
}

void q_sort(void *v[], int left, int right, int (*comp)(void *, void *))
{
    int i, last;

    if (left >= right){
        return;
    }
    swap(v, left, (left+right)/2);
    last = left;
    for (i = left+1; i <= right; i++){
        if ((*comp)(v[i], v[left]) < 0){
            swap(v, ++last, i);
        }
    }
    swap(v, left, last);
    q_sort(v, left, last-1, comp);
    q_sort(v, last+1, right, comp);
}

void swap(void *v[], int i, int j)
{
    void *temp = v[i];
    v[i] = v[j];
    v[j] = temp;
}

int readlines(char *v[], int nlines, int maxlen)
{
    int length, n;
    char line[maxlen], *p;
    n = 0;
    while ((length = get_line(line, maxlen)) > 0){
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

void writelines(const char *v[], int nlines)
{
    int i;
    printf("\n");
    for (i = 0; i < nlines; i++){
        printf("%s\n", v[i]);
    }
}

int numcmp(const char *s1, const char *s2)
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

const char *directoryskip(const char *s)
{
    while (*s && *s != ' ' && !isalnum((unsigned char)*s)){
        s++;
    }
    return s;
}