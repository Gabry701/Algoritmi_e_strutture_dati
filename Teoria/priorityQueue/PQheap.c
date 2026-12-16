#include "PQheap.h"

#include <stdlib.h>

#include "../Item.h"

struct pqueue {
  Item* A;
  int heapsize;
};

static int LEFT(int i) { return (i * 2 + 1); }
static int RIGHT(int i) { return (i * 2 + 2); }
static int PARENT(int i) { return ((i - 1) / 2); }

PQ PQinit(int maxN) {
  PQ pq;
  pq = malloc(sizeof(*pq));
  pq->A = malloc(sizeof(maxN * sizeof(Item)));
  pq->heapsize = 0;
  return pq;
}

void PQfree(PQ pq) {
  free(pq->A);
  free(pq);
}

int PQempty(PQ pq) { return pq->heapsize == 0; }

int PQsize(PQ pq) { return pq->heapsize; }

Item PQshowMax(PQ pq) { return pq->A[0]; }

void PQdisplay(PQ pq) {
  int i;
  for (i = 0; i < pq->heapsize; i++) ITEMstore(pq->A[i]);
}

void PQinsert(PQ pq, Item val) {
    int i;
    i = pq->heapsize++;
    while (i >= 1 && (KEYcmp(KEYget(pq->A[PARENT(i)]), KEYget(val)) < 0)) {
        pq->A[i] = pq->A[PARENT(i)];
        i = (i - 1) / 2;
    }
    pq->A[i] = val;
}

Item PQextractMax(PQ pq) {
    Item val;
    Swap(pq, 0, pq->heapsize - 1);
    val = pq->A[pq->heapsize - 1];
    pq->heapsize--;
    HEAPify(pq, 0);
    return val;
}
