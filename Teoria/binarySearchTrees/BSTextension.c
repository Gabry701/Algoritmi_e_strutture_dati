#include <stdlib.h>
#include "../item.h"
#include "BSTextension.h"

typedef struct BSTnode* link;

static link NEW(Item item, link p, link l, link r,int N;

struct BSTnode {
    Item item;link p;
    link l;link r;
    int N;
};
struct binarysearchtree { 
    link root; 
    link z; 
};


static link NEW(Item item, link p, link l, link r,int N) {
    link x = malloc(sizeof *x);
    x->item = item;
    x->p = p; x->l = l; x->r = r; x->N = N;
    return x;
}

BST BSTinit () {
    BST bst = malloc(sizeof *bst) ;
    bst->root=(bst->z=NEW(ITEMsetVoid(), NULL, NULL, NULL, 0));
    return bst;
}


Item searchSucc(link h, Key k, link z) {
    link p;
    if (h == z) 
        return ITEMsetVoid();
    if (KEYcmp(k, KEYget(h->item))==0) {
        if (h->r != z) 
            return minR(h->r, z);
        else {
            p = h->p;
            while (p != z && h == p->r) {
                h = p; p = p->p; }
                return p->item; 
            } 
        }
    if (KEYcmp(k, KEYget(h->item))==-1)
        return searchSucc(h->l, k, z);
    return searchSucc(h->r, k, z); 
}


Item BSTsucc(BST bst, Key k) {
    return searchSucc(bst->root, k, bst->z); 
}

Item searchPred(link h, Key k, link z) {
    link p;
    if (h == z) 
        return ITEMsetVoid();
    if (KEYcmp(k, KEYget(h->item))==0) {
        if (h->l != z) return maxR(h->l, z);
        else {
        p = h->p;
        while (p != z && h == p->l) {
            h = p; 
             p = p->p;
            }
            return p->item;
        }
    }
    if (KEYcmp(k, KEYget(h->item))==-1)
    return searchPred(h->l, k, z);
    return searchPred(h->r, k, z);
    }
    Item BSTpred(BST bst, Key k) {
    return searchPred(bst->root, k, bst->z);
}