#include "set.h"
#include <stdlib.h>
#include <stdio.h>

struct set
{
    Item *v; 
    int n;
};



SET SETinit(int maxN) {
    SET s;
    s = malloc(sizeof *s);
    s->n = 0;
    s->v = malloc(maxN*sizeof(Item));
    return s;
}


void SETfree(SET s) {
    for (int i = 0; i < s->n; i++)
        free(s->v[i]);
    free(s->v);
    free(s);
}

void SETfill(SET s, Item val) {
    int i;
    for (i = 0; i < s->n; i++) {
    }
}
int SETsearch(SET s, Key k);
SET SETunion(SET s1, SET s2);
SET SETintersection(SET s1, SET s2);
int SETsize(SET s);
int SETempty(SET s);
void SETdisplay(SET s);