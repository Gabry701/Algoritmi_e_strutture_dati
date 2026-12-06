#include <stdio.h>
#include <stdlib.h>

#define N 5

void mergeSort(int A[], int n);
void mergeSort_impl(int A[], int B[], int l, int r);
void merge(int A[], int B[], int l, int c, int r);
int permRip_impl (int pos, int *val_dist, int *sol, int *mark_dist, int n_dist, int n, int cnt);


void mergeSort(int A[], int n) {
    int l = 0, r = n-1;
    int *B;
    B = malloc(n*sizeof(int));
    mergeSort_impl(A, B, l, r);
    free(B);
}

void mergeSort_impl(int A[], int B[], int l, int r) {
    int c;
    if (l >= r) return;
    c = (l+r)/2;
    mergeSort_impl(A, B, l, c);
    mergeSort_impl(A, B, c+1, r);
    merge(A, B, l, c, r);
}

void merge(int A[], int B[], int l, int c, int r) {
    int i, j;
    i = l;
    j = c+1;
    for (int k = l; k <= r; k++) {
        if (i > c)
            B[k] = A[j++];
        else if (j > r)
            B[k] = A[i++];
        else if (A[i] <= A[j])
            B[k] = A[i++];
        else
            B[k] = A[j++];
    }

    for (int k = l; k <= r; k++) {
        A[k] = B[k];
    }
}









int dispS(int pos, int *val, int *sol, int *mark, int n, int k, int cnt) {
    int i;
    if (pos >= k) {
        printf("%d: {  ", cnt+1);
        for (i = 0; i < pos; i++) printf("%d  ", sol[i]);
        printf("}\n");
        return cnt+1;
    }
    for (i = 0; i < n; i++) {
        if (mark[i] == 0) {
            sol[pos] = val[i];
            mark[i] = 1;
            cnt = dispS(pos+1, val, sol, mark, n, k, cnt);
            mark[i] = 0;
        }
    }
    return cnt;
}   

int dispR(int pos, int *val, int *sol, int n, int k, int cnt) {
    int i;
    if (pos >= k) {
        printf("%5d: {  ", cnt+1);
        for (i = 0; i < pos; i++) printf("%d  ", sol[i]);
        printf("}\n");
        return cnt+1;
    }
    for (i = 0; i < n; i++) {
            sol[pos] = val[i];
            cnt = dispR(pos+1, val, sol, n, k, cnt);
    }
    return cnt;
}   

int permS (int pos, int *val, int *sol, int *mark, int n, int cnt) {
    int i;
    if (pos >= n) {
        printf("%5d: {  ", cnt+1);
        for (i = 0; i < pos; i++) printf("%d  ", sol[i]);
        printf("}\n");
        return cnt+1;
    }
    for (int i = 0; i < n; i++) {
        if (mark[i] == 0) {
            sol[pos] = val[i];
            mark[i] = 1;
            cnt = permS(pos+1, val, sol, mark, n, cnt);
            mark[i] = 0;
        }
    }
    return cnt;
}

int permRip(int *val, int *sol, int n) {
    int n_dist = 0, pos = 0, cnt;
    int *mark_dist, *val_dist;
    mergeSort(val, n);

    val_dist = malloc(n*sizeof(int));
    mergeSort(val, n);

    val_dist[n_dist++] = val[0];

    for (int i = 0; i < n; i++) 
        if (val[i] != val_dist[n_dist-1])
            val_dist[n_dist++] = val[i];
    
    mark_dist = calloc(n_dist, sizeof(int));
    for (int i = 0; i < n; i++) {
        if (val_dist[pos] != val[i])
            pos++;
        mark_dist[pos]++;
    }
    
    cnt = permRip_impl (0, val_dist, sol, mark_dist, n_dist, n, 0);

    free(mark_dist);
    free(val_dist);

    return cnt;
}

int permRip_impl (int pos, int *val_dist, int *sol, int *mark_dist, int n_dist, int n, int cnt) {
    int i;
    if (pos >= n) {
        printf("%5d: {  ", cnt+1);
        for (i = 0; i < pos; i++) printf("%d  ", sol[i]);
        printf("}\n");
        return cnt+1;
    }
    for (i = 0; i < n_dist; i++) {
        if (mark_dist[i] > 0) {
            mark_dist[i]--;
            sol[pos] = val_dist[i];
            cnt = permRip_impl(pos+1, val_dist, sol, mark_dist, n_dist, n, cnt);
            mark_dist[i]++;
        }
    }
    return cnt;
}

int comb(int pos, int start, int *val, int *sol, int n, int k, int cnt) {
    int i;
    if (pos >= k) {
        printf("%5d: {  ", cnt+1);
        for (i = 0; i < pos; i++) printf("%d  ", sol[i]);
        printf("}\n");
        return cnt+1;
    }
    for (i = start; i < n; i++) {
        sol[pos] = val[i];
        cnt = comb(pos + 1, i+1, val, sol, n, k, cnt);
    }
    return cnt;
}

int combRip(int pos, int start, int *val, int *sol, int n, int k, int cnt) {
    int i;
    if (pos >= k) {
        printf("%5d: {  ", cnt+1);
        for (i = 0; i < pos; i++) printf("%d  ", sol[i]);
        printf("}\n");
        return cnt+1;
    }
    for (i = start; i < n; i++) {
        sol[pos] = val[i];
        cnt = combRip(pos + 1, i, val, sol, n, k, cnt);
    }
    return cnt;
}


int main(int argc, char *argv[]) {
    int v[N] = {0, 1, 2, 3, 4};
    int k, *sol;
    int *mark;
    mark = calloc(N, sizeof(int));
    k = atoi(argv[1]);
    sol = malloc(k*sizeof(int));
    // dispS(0, v, sol, mark, N, k, 0);
    // dispR(0, v, sol, N, k, 0);
    // permS(0, v, sol, mark, N, 0);
    // permRip(v, sol, N);
    // comb(0, 0, v, sol, N, k, 0);
    combRip(0, 0, v, sol, N, k, 0);
}