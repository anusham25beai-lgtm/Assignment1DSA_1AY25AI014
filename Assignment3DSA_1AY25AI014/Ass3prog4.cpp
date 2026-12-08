#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int left_thread;
    struct Node *left_child;
    char data;
    struct Node *right_child;
    int right_thread;
} Node;

typedef struct {
    Node **items;
    int front, rear;
} Queue;

Node *head = NULL;

Node *newNode(char c) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->left_thread = 0;
    n->left_child = NULL;
    n->data = c;
    n->right_child = NULL;
    n->right_thread = 0;
    return n;
}

void enqueue(Queue *q, Node *n) {
    q->items[q->rear++] = n;
}

Node *dequeue(Queue *q) {
    return q->items[q->front++];
}

Node *buildTree(char *line) {
    char *tok = strtok(line, " \t\n");
    if (!tok || strcmp(tok, "#") == 0) return NULL;
    Node *root = newNode(tok[0]);
    Queue q;
    q.items = (Node **)malloc(512 * sizeof(Node *));
    q.front = q.rear = 0;
    enqueue(&q, root);
    while (q.front != q.rear) {
        Node *cur = dequeue(&q);
        tok = strtok(NULL, " \t\n");
        if (!tok) break;
        if (strcmp(tok, "#") != 0) {
            cur->left_child = newNode(tok[0]);
            enqueue(&q, cur->left_child);
        }
        tok = strtok(NULL, " \t\n");
        if (!tok) break;
        if (strcmp(tok, "#") != 0) {
            cur->right_child = newNode(tok[0]);
            enqueue(&q, cur->right_child);
        }
    }
    return root;
}

int countNullLinks(Node *r) {
    if (!r) return 0;
    return (r->left_child == NULL) + (r->right_child == NULL) + countNullLinks(r->left_child) + countNullLinks(r->right_child);
}

Node *leftmost(Node *r);
Node *insucc(Node *p);

int countThreads(void) {
    int c = 0;
    Node *p = leftmost(head->left_child);
    while (p != head) {
        c += p->left_thread + p->right_thread;
        p = insucc(p);
    }
    return c;
}

void createThreads(Node *r, Node **prev) {
    if (!r) return;
    createThreads(r->left_child, prev);
    if (r->left_child == NULL) {
        r->left_thread = 1;
        r->left_child = (*prev) ? *prev : head;
    }
    if (*prev && (*prev)->right_child == NULL) {
        (*prev)->right_thread = 1;
        (*prev)->right_child = r;
    }
    *prev = r;
    createThreads(r->right_child, prev);
}

Node *leftmost(Node *r) {
    while (r && !r->left_thread) r = r->left_child;
    return r;
}

Node *insucc(Node *p) {
    if (p->right_thread) return p->right_child;
    return leftmost(p->right_child);
}

void tinorder(void) {
    Node *p = leftmost(head->left_child);
    while (p != head) {
        printf("%c ", p->data);
        p = insucc(p);
    }
    printf("\n");
}

void insertRight(Node *parent, Node *child) {
    child->left_thread = 1;
    child->left_child = parent;
    child->right_thread = parent->right_thread;
    child->right_child = parent->right_child;
    parent->right_thread = 0;
    parent->right_child = child;
    if (!child->right_thread) {
        Node *q = leftmost(child->right_child);
        q->left_thread = 1;
        q->left_child = child;
    }
}

void printLinks(void) {
    Node *p = leftmost(head->left_child);
    while (p != head) {
        char lbuf[2] = {p->left_child ? p->left_child->data : '-', 0};
        char rbuf[2] = {p->right_child ? p->right_child->data : '-', 0};
        const char *lt = p->left_child == head ? "head" : lbuf;
        const char *rt = p->right_child == head ? "head" : rbuf;
        printf("%c: left = %s -> %s, right = %s -> %s\n",
               p->data,
               p->left_thread ? "thread" : "child", lt,
               p->right_thread ? "thread" : "child", rt);
        p = insucc(p);
    }
}

int main(void) {
    char line[2048];
    if (!fgets(line, sizeof(line), stdin)) return 0;
    Node *root = buildTree(line);
    int nulls = countNullLinks(root);
    head = newNode('#');
    head->left_child = root;
    head->left_thread = 0;
    head->right_child = head;
    head->right_thread = 0;
    Node *prev = NULL;
    createThreads(root, &prev);
    if (prev) {
        prev->right_thread = 1;
        prev->right_child = head;
    }
    printf("Ordinary NULL links: %d\n", nulls);
    printf("Threads after threading: %d\n", countThreads());
    printf("Inorder through threads: ");
    tinorder();
    printf("Links:\n");
    printLinks();
    Node *x = newNode('X');
    insertRight(root->left_child, x);
    printf("After insert_right(B, X), inorder: ");
    tinorder();
    printf("Threads after insertion: %d\n", countThreads());
    return 0;
}
