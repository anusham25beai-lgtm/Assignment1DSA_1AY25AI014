#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int data;
    struct node *link;
} Node;

Node *newNode(int x)
{
    Node *p = (Node*)malloc(sizeof(Node));
    if (p == NULL) {
        printf("Out of memory\n");
        exit(1);
    }
    p->data = x;
    p->link = NULL;
    return p;
}

void insertFront(Node **head, int x)
{
    Node *p = newNode(x);
    p->link = *head;
    *head = p;
}

void insertEnd(Node **head, int x)
{
    Node *p = newNode(x), *t;
    if (*head == NULL) {
        *head = p;
        return;
    }
    for (t = *head; t->link != NULL; t = t->link)
        ;
    t->link = p;
}

void insertAfter(Node *head, int key, int x)
{
    Node *t = head, *p;
    while (t != NULL && t->data != key)
        t = t->link;
    if (t == NULL) {
        printf("Key %d not found\n", key);
        return;
    }
    p = newNode(x);
    p->link = t->link;
    t->link = p;
}

void deleteKey(Node **head, int key)
{
    Node *t = *head, *trail = NULL;
    while (t != NULL && t->data != key) {
        trail = t;
        t = t->link;
    }
    if (t == NULL) {
        printf("Key %d not found\n", key);
        return;
    }
    if (trail == NULL) {
        *head = t->link;
        printf("Deleted %d (first node)\n", key);
    } else {
        trail->link = t->link;
        printf("Deleted %d (node after %d)\n", key, trail->data);
    }
    free(t);
}

void search(Node *head, int key)
{
    int pos = 1;
    for (; head != NULL; head = head->link, pos++) {
        if (head->data == key) {
            printf("%d found at position %d\n", key, pos);
            return;
        }
    }
    printf("%d not found\n", key);
}

void display(Node *head)
{
    if (head == NULL) {
        printf("Chain is empty\n");
        return;
    }
    for (; head != NULL; head = head->link)
        printf("%d -> ", head->data);
    printf("NULL\n");
}

int length(Node *head)
{
    int n = 0;
    for (; head != NULL; head = head->link)
        n++;
    return n;
}

void invert(Node **head)
{
    Node *lead = *head, *middle = NULL, *trail;
    while (lead != NULL) {
        trail = middle;
        middle = lead;
        lead = lead->link;
        middle->link = trail;
    }
    *head = middle;
}

Node *concat(Node *a, Node *b)
{
    Node *t;
    if (a == NULL)
        return b;
    for (t = a; t->link != NULL; t = t->link)
        ;
    t->link = b;
    return a;
}

int main()
{
    Node *head = NULL, *second, *t;
    int choice, x, key, m, i;
    do {
        printf("\n1.Insert at front\n2.Insert at end\n3.Insert after key\n4.Delete by key\n5.Search\n6.Display\n7.Length\n8.Invert\n9.Concatenate with another chain\n10.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1)
            break;
        switch (choice) {
        case 1:
            printf("Value: ");
            scanf("%d", &x);
            insertFront(&head, x);
            break;
        case 2:
            printf("Value: ");
            scanf("%d", &x);
            insertEnd(&head, x);
            break;
        case 3:
            printf("Key and value: ");
            scanf("%d %d", &key, &x);
            insertAfter(head, key, x);
            break;
        case 4:
            printf("Key: ");
            scanf("%d", &key);
            deleteKey(&head, key);
            break;
        case 5:
            printf("Key: ");
            scanf("%d", &key);
            search(head, key);
            break;
        case 6:
            display(head);
            break;
        case 7:
            printf("Length = %d\n", length(head));
            break;
        case 8:
            invert(&head);
            display(head);
            break;
        case 9:
            second = NULL;
            printf("Number of elements in second chain: ");
            scanf("%d", &m);
            for (i = 0; i < m; i++) {
                scanf("%d", &x);
                insertEnd(&second, x);
            }
            head = concat(head, second);
            display(head);
            break;
        case 10:
            break;
        default:
            printf("Invalid choice\n");
        }
    } while (choice != 10);
    while (head != NULL) {
        t = head;
        head = head->link;
        free(t);
    }
    return 0;
}
