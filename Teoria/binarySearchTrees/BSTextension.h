#ifndef BSTEXT_H
#define BSTEXT_H

#include <../item.h>

typedef struct binarysearchtree *BST;
BST BSTinit();
void BSTfree(BST bst); int BSTcount(BST bst);int BSTempty(BST bst);
Item BSTmin(BST bst); Item BSTmax(BST bst);void BSTinsert_leafI(BST bst, Item x);
void BSTinsert_leafR(BST bst, Item x);
void BSTinsert_root(BST bst, Item x);
Item BSTsearch(BST bst, Key k);
void BSTdelete(BST bst, Key k);
Item BSTselect(BST bst, int r);
void BSTvisit(BST bst, int strategy);
Item BSTsucc(BST bst, Key k);
Item BSTpred(BST bst, Key k);
void BSTbalance(BST bst);

#endif