#include <stdio.h>
#include <stdlib.h>
#include "..\item.h"


typedef struct node_s Node, *link;



struct node_s {
    Item val;
    link next;
};

link newNode(Item val, link next) {
    link x;
    x = malloc(sizeof *x);
    if (x == NULL) return NULL;
    x->val = val;
    x->next = next;
    return x;
}


void headInsert(link *hp, Item item) {
    *hp = newNode(item, *hp);
}

void insListTail (link *hp, Item item) {
    link x;
    if (*hp == NULL) *hp = newNode(item, NULL);
    else {
        for (x = *hp; x->next != NULL; x = x->next);
        x->next = newNode(*hp, NULL);
    }
}

void insTailFast (link *hp, link *tp, Item item) {
    if (*hp == NULL) 
        *hp = *tp = newNode(item, NULL);
    else {
        (*tp)->next = newNode(item, NULL); 
        *tp = (*tp)->next;
    }
}


Item search(link h, Key k) {
    link x;
    for (x = h; x != NULL; x = x->next) 
        if (KEYeq(KEYget(x->val), k))
            return x->val;
    return ITEMsetvoid();
}

void delHead(link *hp) {
    link t;
    if (*hp == NULL) return;
    t = *hp;
    *hp = (*hp)->next;
    free(t);
}

Item extractHead(link *hp) {
    link t;
    Item tmp;
    if (*hp == NULL) return ITEMsetvoid();
    t = *hp;
    tmp = t->val;
    *hp = (*hp)->next;
    free(t);
    return tmp;
}


void delSpecific (link *hp, Key k) {
    link *xp, t;
    for (xp = hp; (*xp) != NULL; xp = &((*xp)->next)) 
        if (KEYeq(KEYget((*xp)->val), k)) {
            t = *xp;
            *xp = (*xp)->next;
            free(t);
            break;
        }
}

void extractSpecific (link *hp, Key k) {
    link *xp, t;
    Item tmp = ITEMsetvoid();
    for (xp = hp; (*xp) != NULL; xp = &((*xp)->next)) 
        if (KEYeq(KEYget((*xp)->val), k)) {
            t = *xp;
            tmp = t->val;
            *xp = (*xp)->next;
            free(t);
            break;
        }
    return tmp;
}


void sortedListIns(link *hp, Item val) {
    link x, p;
    if (*hp == NULL || ITEMgreater((*hp)->val, val)) *hp = newNode(val, *hp);
    else {
        for (x = (*hp)->next, p = *hp; x != NULL && ITEMgreater(val, p->val); p = x, x = x->next);
        p->next = newNode(val, x);
    }
}

Item sortedSearch (link h, Key k) {
    link x;
    for (x = h; x != NULL && !KEYlt(k, KEYget(x->val)); x = x->next) {
        if (KEYeq(k, KEYget(x->val)))
            return x->val;
    }
    return ITEMsetvoid();
}

void delNode (link *hp, Key k) {
    link x, p, t;
    if (*hp == NULL) return;
    for (x = *hp, p = NULL; x != NULL && !KEylt(k, KEYget(x->val)); p = x, x = x->next)
        if (KEYeq(k, KEYget(x->val))) {
            if (x == *hp) 
                *hp = (*hp)->next;
            
            else 
                p->next = x->next;
            free(x);
            break;
        }
}



int main () {
    
}


