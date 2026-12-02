
#include <stdlib.h>
#include <string.h>

int parent[100001];
int sz[100001];

int findParent(int x) {
    if (parent[x] != x)
        parent[x] = findParent(parent[x]);
    return parent[x];
}

void unite(int a, int b) {
    a = findParent(a);
    b = findParent(b);

    if (a == b) return;

    if (sz[a] < sz[b]) {
        int temp = a;
        a = b;
        b = temp;
    }

    parent[b] = a;
    sz[a] += sz[b];
}

int cmp(const void* a, const void* b) {
    return (*(char*)a - *(char*)b);
}

char* smallestStringWithSwaps(char* s, int** pairs,
                               int pairsSize, int* pairsColSize) {
    int n = strlen(s);

    for (int i = 0; i < n; i++) {
        parent[i] = i;
        sz[i] = 1;
    }

    for (int i = 0; i < pairsSize; i++) {
        unite(pairs[i][0], pairs[i][1]);
    }

    int count[100001] = {0};

    for (int i = 0; i < n; i++) {
        count[findParent(i)]++;
    }

    char** chars = malloc(n * sizeof(char*));
    int* pos = calloc(n, sizeof(int));

    for (int i = 0; i < n; i++) {
        if (count[i] > 0) {
            chars[i] = malloc(count[i] * sizeof(char));
        } else {
            chars[i] = NULL;
        }
    }

    for (int i = 0; i < n; i++) {
        int root = findParent(i);
        chars[root][pos[root]++] = s[i];
    }

    for (int i = 0; i < n; i++) {
        if (count[i] > 0) {
            qsort(chars[i], count[i], sizeof(char), cmp);
        }
    }

    memset(pos, 0, n * sizeof(int));

    for (int i = 0; i < n; i++) {
        int root = findParent(i);
        s[i] = chars[root][pos[root]++];
    }

    for (int i = 0; i < n; i++) {
        free(chars[i]);
    }

    free(chars);
    free(pos);

    return s;
}
