#ifndef HEADER_CMP
#define HEADER_CMP

int numcmp(const char *s1, const char *s2);
int str_cmp(const char *s1, const char *s2);
int cmpwrapper(const char *s1, const char *s2);

extern int is_numeric;
extern int is_reverse;
extern int is_ignore;
extern int is_directory;
extern int is_field;
extern int fieldn;

#endif