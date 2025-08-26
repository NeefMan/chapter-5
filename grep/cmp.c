#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>

#include "utils.h"
#include "cmp.h"

int cmpwrapper(const char *s1, const char *s2)
{
    int result;   
    if (is_numeric){
        result = numcmp(s1, s2);
    }else{
        result = str_cmp(s1, s2);
    }
    return is_reverse ? result * -1 : result;
}

int str_cmp(const char *s1, const char *s2)
{
    unsigned char c1, c2;
    char *s1p = (char*)s1, *s2p = (char*)s2;
    if (is_field){
        fieldincrement(fieldn, &s1p);
        fieldincrement(fieldn, &s2p);
    }
    if (is_directory){
        directoryskip(&s1p);
        directoryskip(&s2p);
    }
    while (is_ignore 
        ? (c1 = tolower((unsigned char)*s1p)) == (c2 = tolower((unsigned char)*s2p)) 
        : (c1 = *s1p) == (c2 = *s2p)){
        if (!c1 || c1 == ' ' || c1 == '\t'){
            return 0;
        }
        s1p++;
        s2p++;
        if (is_directory){
            directoryskip(&s1p);
            directoryskip(&s2p);
        }
    }
    return c1 - c2;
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