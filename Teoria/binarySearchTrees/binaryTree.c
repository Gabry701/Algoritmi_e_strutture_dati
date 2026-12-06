#include <stdio.h>
#include <../item.h>
#include <stdlib.h>

typedef struct node *link;

struct node {
    Item item;
    link left;
    link right;
};
int count(link root) {
    if (root == NULL)
        return 0;
    return count(root->left) + count(root->right) + 1;
}

int height(link root) {
    int u, v;
    if (root == NULL)
    return -1;
    u = height(root->left); v = height(root->right);if (u>v)
    return u+1;
    return v+1;
}
// stampa root, left, right
void preOrder(link root){
    if (root == NULL)return;
printf("%s ",root->item);
preOrder(root->left);
preOrder(root->right);
}

// stampa left root right
void preOrder(link root){
    if (root == NULL)return;
    printf("%s ",root->item);
    preOrder(root->left);
    preOrder(root->right);
}


void postOrder(link root){
    if (root == NULL)
        return;
    postOrder(root->left);
    postOrder(root->right);
    printf("%s ",root->item);
}


// dal confronto nodo a nodo di 2 delle 3 stampe si può ricostruire l'albero