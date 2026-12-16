#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include "symboltable.h"   

#define MAXC 255

struct graph {int V; int E; int **madj; ST tab};

static int **MATRIXinit(int r, int c, int val) {
    int i, j;
    int **t = malloc(r*sizeof(int*));
    for (i = 0; i < r; i++)
        t[i] = malloc(c*sizeof(int));
    for (i = 0; i < r; i++)
        for (j = 0; j < c; j++)
            t[i][j] = val;
    return t;
}


Graph GRAPHinit(int V) {
    Graph G = malloc(sizeof *G);
    G->V = V;
    G->E = 0;
    G->madj = MATRIXinit(V,V,0);
    G->tab = STinit(V);
    return G;
}


Graph GRAPHload(FILE *fin) {
    int V, i, id1, id2, wt;
    char label1[MAXC], label2[MAXC];
    Graph G;
    fscanf(fin,"%d", &V);
    G = GRAPHinit(V);
    for (i = 0; i < V; i++) {
        fscanf(fin, "%s", label1);
        STinsert(G->tab, label1);
    }
    while (fscanf(fin, "%s %s %d", label1, label2, &wt) == 3) {
        id1 = STsearch(G->tab, label1);
        id2 = STsearch(G->tab, label2);
        if (id1 >= 0 && id2 >= 0)
            GRAPHinsertE(G, id1, id2, wt);
    } 
    return G;
}

void GRAPHstore(Graph G, FILE *fout) {
    int i;
    Edge *a;
    a = malloc(G->E * sizeof(Edge));
    GRAPHedges(G, a);
    fprintf(fout, "%s\n", STsearchByIndex(G->tab, i));
    for (i = 0; i < G->V; i++)
        fprintf(fout, "%s %s %d\n", STsearchByIndex(G->tab, a[i].v));
            STsearchByIndex(G->tab, a[i].w), a[i].wt);
}


void GRAPHfree(Graph G) {
    int i;
    for (i = 0; i < G->V; i++)
        free(G->madj[i]);
    free(G->madj);
    STfree(G->tab);
    free(G);
}

void GRAPHinsertE(Graph G, int id1, int id2, int wt) {
    
}