#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char data;
    struct Node *left, *right;
} Node;

typedef struct {
    Node **items;
    int front, rear, cap;
} Queue;

void initQueue(Queue *q, int cap) {
    q->items = (Node **)malloc(cap * sizeof(Node *));
    q->front = q->rear = 0;
    q->cap = cap;
}

void enqueue(Queue *q, Node *n) {
    q->items[q->rear++] = n;
}

Node *dequeue(Queue *q) {
    return q->items[q->front++];
}

int empty(Queue *q) {
    return q->front == q->rear;
}

Node *newNode(char c) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->data = c;
    n->left = n->right = NULL;
    return n;
}

Node *buildTree(char *line) {
    char *tok = strtok(line, " \t\n");
    if (tok == NULL || strcmp(tok, "#") == 0) return NULL;
    Node *root = newNode(tok[0]);
    Queue q;
    initQueue(&q, 512);
    enqueue(&q, root);
    while (!empty(&q)) {
        Node *cur = dequeue(&q);
        tok = strtok(NULL, " \t\n");
        if (tok == NULL) break;
        if (strcmp(tok, "#") != 0) {
            cur->left = newNode(tok[0]);
            enqueue(&q, cur->left);
        }
        tok = strtok(NULL, " \t\n");
        if (tok == NULL) break;
        if (strcmp(tok, "#") != 0) {
            cur->right = newNode(tok[0]);
            enqueue(&q, cur->right);
        }
    }
    return root;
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

void postorder(Node *r) {
    if (!r) return;
    postorder(r->left);
    postorder(r->right);
    printf("%c ", r->data);
}

void iterativeInorder(Node *r) {
    Node *stack[256];
    int top = -1;
    Node *cur = r;
    while (cur || top >= 0) {
        while (cur) {
            stack[++top] = cur;
            cur = cur->left;
        }
        cur = stack[top--];
        printf("%c ", cur->data);
        cur = cur->right;
    }
}

void levelOrder(Node *r) {
    if (!r) return;
    Queue q;
    initQueue(&q, 512);
    enqueue(&q, r);
    while (!empty(&q)) {
        Node *cur = dequeue(&q);
        printf("%c ", cur->data);
        if (cur->left) enqueue(&q, cur->left);
        if (cur->right) enqueue(&q, cur->right);
    }
}

int countNodes(Node *r) {
    if (!r) return 0;
    return 1 + countNodes(r->left) + countNodes(r->right);
}

int countLeaves(Node *r) {
    if (!r) return 0;
    if (!r->left && !r->right) return 1;
    return countLeaves(r->left) + countLeaves(r->right);
}

int countDegree2(Node *r) {
    if (!r) return 0;
    int own = (r->left && r->right) ? 1 : 0;
    return own + countDegree2(r->left) + countDegree2(r->right);
}

int countDegree1(Node *r) {
    if (!r) return 0;
    int own = ((r->left && !r->right) || (!r->left && r->right)) ? 1 : 0;
    return own + countDegree1(r->left) + countDegree1(r->right);
}

int height(Node *r) {
    if (!r) return 0;
    int l = height(r->left);
    int h = height(r->right);
    return 1 + (l > h ? l : h);
}

int main(void) {
    char line[2048];
    if (!fgets(line, sizeof(line), stdin)) return 0;
    Node *root = buildTree(line);
    int n = countNodes(root);
    int leaves = countLeaves(root);
    int d2 = countDegree2(root);
    int d1 = countDegree1(root);
    int h = height(root);
    printf("Preorder: ");
    preorder(root);
    printf("\nInorder: ");
    inorder(root);
    printf("\nPostorder: ");
    postorder(root);
    printf("\nIterative inorder: ");
    iterativeInorder(root);
    printf("\nLevel order: ");
    levelOrder(root);
    printf("\nNodes: %d\n", n);
    printf("Leaves: %d\n", leaves);
    printf("Degree-2 nodes: %d\n", d2);
    printf("Degree-1 nodes: %d\n", d1);
    printf("Height: %d\n", h);
    printf("Check n0 = n2 + 1: %d = %d + 1 -> %s\n", leaves, d2, leaves == d2 + 1 ? "true" : "false");
    printf("Maximum nodes for height %d: %d\n", h, (1 << h) - 1);
    printf("Full binary tree: %s\n", d1 == 0 ? "yes" : "no");
    return 0;
}
