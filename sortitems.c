
#include <stdlib.h>

int* sortItems(int n, int m, int* group, int groupSize,
               int** beforeItems, int beforeItemsSize,
               int* beforeItemsColSize, int* returnSize) {

    int G = m;

    for (int i = 0; i < n; i++) {
        if (group[i] == -1)
            group[i] = G++;
    }

    int *ih = malloc(n * sizeof(int));
    int *gh = malloc(G * sizeof(int));

    int *it = malloc((n * n + 1) * sizeof(int));
    int *in = malloc((n * n + 1) * sizeof(int));

    int *gt = malloc((n * n + 1) * sizeof(int));
    int *gn = malloc((n * n + 1) * sizeof(int));

    int *ideg = calloc(n, sizeof(int));
    int *gdeg = calloc(G, sizeof(int));

    for (int i = 0; i < n; i++) ih[i] = -1;
    for (int i = 0; i < G; i++) gh[i] = -1;

    int ie = 0, ge = 0;

    for (int v = 0; v < n; v++) {
        for (int j = 0; j < beforeItemsColSize[v]; j++) {
            int u = beforeItems[v][j];

            if (group[u] == group[v]) {
                it[ie] = v;
                in[ie] = ih[u];
                ih[u] = ie++;
                ideg[v]++;
            } else {
                gt[ge] = group[v];
                gn[ge] = gh[group[u]];
                gh[group[u]] = ge++;
                gdeg[group[v]]++;
            }
        }
    }

    int *queue = malloc((n + G) * sizeof(int));
    int *itemOrder = malloc(n * sizeof(int));
    int *groupOrder = malloc(G * sizeof(int));

    int front = 0, rear = 0, cnt = 0;

    for (int i = 0; i < n; i++)
        if (ideg[i] == 0)
            queue[rear++] = i;

    while (front < rear) {
        int u = queue[front++];
        itemOrder[cnt++] = u;

        for (int e = ih[u]; e != -1; e = in[e]) {
            int v = it[e];
            if (--ideg[v] == 0)
                queue[rear++] = v;
        }
    }

    if (cnt != n)
        goto impossible;

    front = rear = cnt = 0;

    for (int i = 0; i < G; i++)
        if (gdeg[i] == 0)
            queue[rear++] = i;

    while (front < rear) {
        int u = queue[front++];
        groupOrder[cnt++] = u;

        for (int e = gh[u]; e != -1; e = gn[e]) {
            int v = gt[e];
            if (--gdeg[v] == 0)
                queue[rear++] = v;
        }
    }

    if (cnt != G)
        goto impossible;

    int *head = malloc(G * sizeof(int));
    int *tail = malloc(G * sizeof(int));
    int *next = malloc(n * sizeof(int));

    for (int i = 0; i < G; i++)
        head[i] = tail[i] = -1;

    for (int i = 0; i < n; i++) {
        int x = itemOrder[i];
        int g = group[x];

        next[x] = -1;

        if (head[g] == -1)
            head[g] = x;
        else
            next[tail[g]] = x;

        tail[g] = x;
    }

    int *ans = malloc(n * sizeof(int));
    int k = 0;

    for (int i = 0; i < G; i++) {
        int g = groupOrder[i];

        for (int x = head[g]; x != -1; x = next[x])
            ans[k++] = x;
    }

    *returnSize = k;

    free(head);
    free(tail);
    free(next);
    free(queue);
    free(itemOrder);
    free(groupOrder);
    free(ih);
    free(gh);
    free(it);
    free(in);
    free(gt);
    free(gn);
    free(ideg);
    free(gdeg);

    return ans;

impossible:
    *returnSize = 0;

    free(queue);
    free(itemOrder);
    free(groupOrder);
    free(ih);
    free(gh);
    free(it);
    free(in);
    free(gt);
    free(gn);
    free(ideg);
    free(gdeg);

    return NULL;
}
