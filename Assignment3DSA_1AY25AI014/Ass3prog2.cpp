#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char data;
    struct Node *left, *right;
} Node;

Node *newNode(char c) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->data = c;
    n->left = n->right = NULL;
    return n;
}

int findIndex(char *in, int il, int ir, char c) {
    for (int i = il; i <= ir; i++)
        if (in[i] == c) return i;
    return -1;
}

Node *build(char *pre, char *in, int pl, int pr, int il, int ir, int *err) {
    if (pl > pr) return NULL;
    Node *root = newNode(pre[pl]);
    int k = findIndex(in, il, ir, pre[pl]);
    if (k < 0) {
        *err = 1;
        return root;
    }
    int leftSize = k - il;
    root->left = build(pre, in, pl + 1, pl + leftSize, il, k - 1, err);
    root->right = build(pre, in, pl + leftSize + 1, pr, k + 1, ir, err);
    return root;
}

void postorder(Node *r) {
    if (!r) return;
    postorder(r->left);
    postorder(r->right);
    printf("%c ", r->data);
}

void preorder(Node *r) {
    if (!r) return;
    printf("%c ", r->data);
    preorder(r->left);
    preorder(r->right);
}

void inorder(Node *r) {
    if (!r) return;
    inorder(r->left);
    printf("%c ", r->data);
    inorder(r->right);
}

int height(Node *r) {
    if (!r) return 0;
    int a = height(r->left), b = height(r->right);
    return 1 + (a > b ? a : b);
}

int count(Node *r) {
    if (!r) return 0;
    return 1 + count(r->left) + count(r->right);
}

void fillArray(Node *r, char *a, int idx, int *maxIdx) {
    if (!r) return;
    a[idx] = r->data;
    if (idx > *maxIdx) *maxIdx = idx;
    fillArray(r->left, a, 2 * idx, maxIdx);
    fillArray(r->right, a, 2 * idx + 1, maxIdx);
}

Node *nodeAt(Node *r, int idx, int cur) {
    if (!r) return NULL;
    if (cur == idx) return r;
    Node *x = nodeAt(r->left, idx, 2 * cur);
    if (x) return x;
    return nodeAt(r->right, idx, 2 * cur + 1);
}


void makePre(Node *r, char *s, int *i) {
    if (!r) return;
    s[(*i)++] = r->data;
    makePre(r->left, s, i);
    makePre(r->right, s, i);
}

void makeIn(Node *r, char *s, int *i) {
    if (!r) return;
    makeIn(r->left, s, i);
    s[(*i)++] = r->data;
    makeIn(r->right, s, i);
}

int main(void) {
    char pre[256], in[256];
    int query;
    if (scanf("%255s %255s %d", pre, in, &query) != 3) return 0;
    int n = strlen(pre);
    if ((int)strlen(in) != n) {
        printf("Error: preorder and inorder lengths differ.\n");
        return 0;
    }
    int countPre[256] = {0}, countIn[256] = {0};
    for (int i = 0; i < n; i++) {
        countPre[(unsigned char)pre[i]]++;
        countIn[(unsigned char)in[i]]++;
    }
    for (int i = 0; i < 256; i++) {
        if (countPre[i] != countIn[i]) {
            printf("Error: character present in only one sequence or repeated.\n");
            return 0;
        }
    }
    int err = 0;
    Node *root = build(pre, in, 0, n - 1, 0, n - 1, &err);
    if (err) {
        printf("Error: inconsistent traversal input.\n");
        return 0;
    }
    printf("Postorder: ");
    postorder(root);
    printf("\nRegenerated preorder: ");
    preorder(root);
    printf("\nRegenerated inorder: ");
    inorder(root);
    char vp[256], vi[256];
    int ip = 0, ii = 0;
    makePre(root, vp, &ip);
    makeIn(root, vi, &ii);
    vp[ip] = '\0';
    vi[ii] = '\0';
    printf("\nVerification: %s\n", (strcmp(vp, pre) == 0 && strcmp(vi, in) == 0) ? "preorder and inorder match the input" : "mismatch");
    char arr[512];
    for (int i = 0; i < 512; i++) arr[i] = '.';
    int maxIdx = 0;
    fillArray(root, arr, 1, &maxIdx);
    printf("Array representation (index 1 first):\n");
    for (int i = 1; i <= maxIdx; i++) printf("%d:%c ", i, arr[i]);
    printf("\n");
    printf("Index %d: parent = ", query);
    if (query > 1) printf("%c", arr[query / 2]);
    else printf("none");
    printf(", left child = ");
    if (2 * query <= maxIdx && arr[2 * query] != '.') printf("%c", arr[2 * query]);
    else printf("none");
    printf(", right child = ");
    if (2 * query + 1 <= maxIdx && arr[2 * query + 1] != '.') printf("%c", arr[2 * query + 1]);
    else printf("none");
    printf("\n");
    Node *qn = nodeAt(root, query, 1);
    if (qn) {
        printf("Pointer comparison at index %d: node %c, left %c, right %c\n",
               query, qn->data,
               qn->left ? qn->left->data : '-',
               qn->right ? qn->right->data : '-');
    } else {
        printf("Pointer comparison at index %d: no node\n", query);
    }
    int h = height(root);
    int capacity = (1 << h) - 1;
    printf("Height: %d, cells needed by array: %d, nodes used: %d, wasted: %d\n",
           h, capacity, n, capacity - n);
    return 0;
}
