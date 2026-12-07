#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char ch;
    struct node *link;
} Node;

Node *newNode(char c)
{
    Node *p = (Node*)malloc(sizeof(Node));
    if (p == NULL) {
        printf("Out of memory\n");
        exit(1);
    }
    p->ch = c;
    p->link = NULL;
    return p;
}

void push(Node **top, char c)
{
    Node *p = newNode(c);
    p->link = *top;
    *top = p;
}

char pop(Node **top)
{
    Node *p = *top;
    char c = p->ch;
    *top = p->link;
    free(p);
    return c;
}

void enqueue(Node **front, Node **rear, char c)
{
    Node *p = newNode(c);
    if (*rear == NULL)
        *front = p;
    else
        (*rear)->link = p;
    *rear = p;
}

char dequeue(Node **front, Node **rear)
{
    Node *p = *front;
    char c = p->ch;
    *front = p->link;
    if (*front == NULL)
        *rear = NULL;
    free(p);
    return c;
}

int main()
{
    char word[100];
    printf("Enter a word (0 to quit): ");
    while (scanf("%99s", word) == 1 && strcmp(word, "0") != 0) {
        Node *top = NULL, *front = NULL, *rear = NULL;
        int i, n = strlen(word), same = 1;
        char a, b;
        for (i = 0; i < n; i++) {
            push(&top, word[i]);
            enqueue(&front, &rear, word[i]);
        }
        for (i = 0; i < n; i++) {
            a = pop(&top);
            b = dequeue(&front, &rear);
            printf("stack: %c  queue: %c\n", a, b);
            if (a != b)
                same = 0;
        }
        if (same)
            printf("%s is a palindrome\n", word);
        else
            printf("%s is not a palindrome\n", word);
        printf("\nEnter a word (0 to quit): ");
    }
    return 0;
}
