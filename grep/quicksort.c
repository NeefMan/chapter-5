#include "cmp.h"
#include "quicksort.h"

void q_sort(void *v[], int left, int right)
{
    int i, last;

    if (left >= right){
        return;
    }
    swap(v, left, (left+right)/2);
    last = left;
    for (i = left+1; i <= right; i++){
        if (cmpwrapper(v[i], v[left]) < 0){
            swap(v, ++last, i);
        }
    }
    swap(v, left, last);
    q_sort(v, left, last-1);
    q_sort(v, last+1, right);
}

void swap(void *v[], int i, int j)
{
    void *temp = v[i];
    v[i] = v[j];
    v[j] = temp;
}