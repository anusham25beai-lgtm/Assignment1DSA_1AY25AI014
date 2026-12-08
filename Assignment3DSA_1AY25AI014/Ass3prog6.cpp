#include <stdio.h>
#include <stdlib.h>

typedef struct EdgeNode {
    int v;
    struct EdgeNode *next;
} EdgeNode;

typedef struct {
    int n;
    EdgeNode **list;
} Graph;

Graph *createGraph(int n) {
    Graph *g = (Graph *)malloc(sizeof(Graph));
    g->n = n;
    g->list = (EdgeNode **)malloc(n * sizeof(EdgeNode *));
    for (int i = 0; i < n; i++) g->list[i] = NULL;
    return g;
}

void addEdge(Graph *g, int u, int v) {
    EdgeNode *a = (EdgeNode *)malloc(sizeof(EdgeNode));
    a->v = v;
    a->next = g->list[u];
    g->list[u] = a;
    EdgeNode *b = (EdgeNode *)malloc(sizeof(EdgeNode));
    b->v = u;
    b->next = g->list[v];
    g->list[v] = b;
}

void sortLists(Graph *g) {
    for (int i = 0; i < g->n; i++) {
        for (EdgeNode *p = g->list[i]; p; p = p->next) {
            for (EdgeNode *q = p->next; q; q = q->next) {
                if (p->v > q->v) {
                    int t = p->v;
                    p->v = q->v;
                    q->v = t;
                }
            }
        }
    }
}

int visited[100];
int dfn[100], low[100], parent[100], timer;
int ap[100];

void dfs(Graph *g, int u) {
    visited[u] = 1;
    printf("%d ", u);
    for (EdgeNode *p = g->list[u]; p; p = p->next)
        if (!visited[p->v]) dfs(g, p->v);
}

void bfs(Graph *g, int s) {
    int q[100], front = 0, rear = 0;
    for (int i = 0; i < g->n; i++) visited[i] = 0;
    visited[s] = 1;
    q[rear++] = s;
    while (front < rear) {
        int u = q[front++];
        printf("%d ", u);
        for (EdgeNode *p = g->list[u]; p; p = p->next) {
            if (!visited[p->v]) {
                visited[p->v] = 1;
                q[rear++] = p->v;
            }
        }
    }
}

void components(Graph *g) {
    for (int i = 0; i < g->n; i++) visited[i] = 0;
    int count = 0;
    for (int i = 0; i < g->n; i++) {
        if (!visited[i]) {
            count++;
            printf("Component %d: ", count);
            dfs(g, i);
            printf("\n");
        }
    }
    printf("Total components: %d\n", count);
}

void dfsTree(Graph *g, int u, int *edges) {
    visited[u] = 1;
    for (EdgeNode *p = g->list[u]; p; p = p->next) {
        if (!visited[p->v]) {
            printf("(%d,%d) ", u, p->v);
            (*edges)++;
            dfsTree(g, p->v, edges);
        }
    }
}

void bfsTree(Graph *g, int s, int *edges) {
    int q[100], front = 0, rear = 0;
    for (int i = 0; i < g->n; i++) visited[i] = 0;
    visited[s] = 1;
    q[rear++] = s;
    while (front < rear) {
        int u = q[front++];
        for (EdgeNode *p = g->list[u]; p; p = p->next) {
            if (!visited[p->v]) {
                visited[p->v] = 1;
                printf("(%d,%d) ", u, p->v);
                (*edges)++;
                q[rear++] = p->v;
            }
        }
    }
}

void articulation(Graph *g, int u) {
    visited[u] = 1;
    dfn[u] = low[u] = ++timer;
    int children = 0;
    for (EdgeNode *p = g->list[u]; p; p = p->next) {
        int v = p->v;
        if (!visited[v]) {
            children++;
            parent[v] = u;
            articulation(g, v);
            if (low[v] < low[u]) low[u] = low[v];
            if (parent[u] == -1 && children > 1) ap[u] = 1;
            if (parent[u] != -1 && low[v] >= dfn[u]) ap[u] = 1;
        } else if (v != parent[u]) {
            if (dfn[v] < low[u]) low[u] = dfn[v];
        }
    }
}

int main(void) {
    int n, e;
    if (scanf("%d %d", &n, &e) != 2) return 0;
    Graph *g = createGraph(n);
    for (int i = 0; i < e; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        addEdge(g, u, v);
    }
    sortLists(g);
    for (int i = 0; i < n; i++) visited[i] = 0;
    printf("DFS from 0: ");
    dfs(g, 0);
    printf("\n");
    printf("BFS from 0: ");
    bfs(g, 0);
    printf("\n");
    components(g);
    for (int i = 0; i < n; i++) visited[i] = 0;
    int edges = 0;
    printf("DFS spanning tree edges: ");
    dfsTree(g, 0, &edges);
    printf("\nDFS tree edge count: %d\n", edges);
    for (int i = 0; i < n; i++) visited[i] = 0;
    edges = 0;
    printf("BFS spanning tree edges: ");
    bfsTree(g, 0, &edges);
    printf("\nBFS tree edge count: %d\n", edges);
    for (int i = 0; i < n; i++) {
        visited[i] = 0;
        parent[i] = -1;
        ap[i] = 0;
    }
    timer = 0;
    for (int i = 0; i < n; i++)
        if (!visited[i]) articulation(g, i);
    printf("Articulation points: ");
    for (int i = 0; i < n; i++) if (ap[i]) printf("%d ", i);
    printf("\n");
    return 0;
}
