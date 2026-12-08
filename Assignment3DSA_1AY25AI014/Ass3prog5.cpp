#include <stdio.h>
#include <stdlib.h>

typedef struct EdgeNode {
    int v;
    struct EdgeNode *next;
} EdgeNode;

typedef struct {
    int n;
    int **matrix;
    EdgeNode **list;
    int directed;
    int edges;
} Graph;

Graph *createGraph(int n, int directed) {
    Graph *g = (Graph *)malloc(sizeof(Graph));
    g->n = n;
    g->directed = directed;
    g->edges = 0;
    g->matrix = (int **)malloc((n + 1) * sizeof(int *));
    g->list = (EdgeNode **)malloc((n + 1) * sizeof(EdgeNode *));
    for (int i = 0; i <= n; i++) {
        g->matrix[i] = (int *)calloc(n + 1, sizeof(int));
        g->list[i] = NULL;
    }
    return g;
}

int exists(Graph *g, int u, int v) {
    for (EdgeNode *p = g->list[u]; p; p = p->next)
        if (p->v == v) return 1;
    return 0;
}

int insertEdge(Graph *g, int u, int v) {
    if (u < 0 || v < 0 || u >= g->n || v >= g->n || u == v) return 0;
    if (exists(g, u, v)) return 0;
    EdgeNode *a = (EdgeNode *)malloc(sizeof(EdgeNode));
    a->v = v;
    a->next = g->list[u];
    g->list[u] = a;
    g->matrix[u][v] = 1;
    if (!g->directed) {
        EdgeNode *b = (EdgeNode *)malloc(sizeof(EdgeNode));
        b->v = u;
        b->next = g->list[v];
        g->list[v] = b;
        g->matrix[v][u] = 1;
    }
    g->edges++;
    return 1;
}

int deleteEdge(Graph *g, int u, int v) {
    if (u < 0 || v < 0 || u >= g->n || v >= g->n) return 0;
    int removed = 0;
    EdgeNode **p = &g->list[u];
    while (*p) {
        if ((*p)->v == v) {
            EdgeNode *t = *p;
            *p = t->next;
            free(t);
            removed = 1;
            break;
        }
        p = &(*p)->next;
    }
    if (!removed) return 0;
    g->matrix[u][v] = 0;
    if (!g->directed) {
        EdgeNode **q = &g->list[v];
        while (*q) {
            if ((*q)->v == u) {
                EdgeNode *t = *q;
                *q = t->next;
                free(t);
                break;
            }
            q = &(*q)->next;
        }
        g->matrix[v][u] = 0;
    }
    g->edges--;
    return 1;
}

int adjacent(Graph *g, int u, int v) {
    return g->matrix[u][v];
}

int isEmpty(Graph *g) {
    return g->edges == 0;
}

int main(void) {
    int n, e, directed;
    if (scanf("%d %d %d", &n, &e, &directed) != 3) return 0;
    Graph *g = createGraph(n, directed);
    for (int i = 0; i < e; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        if (!insertEdge(g, u, v)) printf("Rejected edge %d %d\n", u, v);
    }
    printf("Adjacency matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) printf("%d ", g->matrix[i][j]);
        printf("\n");
    }
    printf("Adjacency lists:\n");
    for (int i = 0; i < n; i++) {
        printf("%d:", i);
        for (EdgeNode *p = g->list[i]; p; p = p->next) printf(" %d", p->v);
        printf("\n");
    }
    if (!directed) {
        int sum = 0;
        for (int i = 0; i < n; i++) {
            int deg = 0;
            for (EdgeNode *p = g->list[i]; p; p = p->next) deg++;
            printf("degree(%d) = %d\n", i, deg);
            sum += deg;
        }
        printf("e = %d, sum(degrees)/2 = %d\n", g->edges, sum / 2);
    } else {
        int sumOut = 0, sumIn = 0;
        for (int i = 0; i < n; i++) {
            int out = 0, in = 0;
            for (EdgeNode *p = g->list[i]; p; p = p->next) out++;
            for (int j = 0; j < n; j++) if (g->matrix[j][i]) in++;
            printf("vertex %d: in-degree = %d, out-degree = %d\n", i, in, out);
            sumOut += out;
            sumIn += in;
        }
        printf("e = %d, sum(out) = %d, sum(in) = %d\n", g->edges, sumOut, sumIn);
    }
    int listNodes = n + (directed ? g->edges : 2 * g->edges);
    printf("Matrix memory: %d cells\n", n * n);
    printf("List memory: %d nodes\n", listNodes);
    printf("Sparse graph: adjacency list is better\n");
    return 0;
}
