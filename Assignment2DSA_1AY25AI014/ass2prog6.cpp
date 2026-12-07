#include <stdio.h>
#include <stdlib.h>

typedef struct node *node_pointer;
struct node {
    node_pointer llink;
    int item;
    node_pointer rlink;
};

void dinsert(node_pointer node, node_pointer newnode)
{
    newnode->llink = node;
    newnode->rlink = node->rlink;
    node->rlink->llink = newnode;
    node->rlink = newnode;
}

void ddelete(node_pointer node, node_pointer deleted)
{
    if (node == deleted) {
        printf("Deletion of the head node is not permitted\n");
        return;
    }
    deleted->llink->rlink = deleted->rlink;
    deleted->rlink->llink = deleted->llink;
    free(deleted);
}

int verify(node_pointer head)
{
    node_pointer p = head;
    do {
        if (p != p->llink->rlink || p != p->rlink->llink)
            return 0;
        p = p->rlink;
    } while (p != head);
    return 1;
}

node_pointer find(node_pointer head, int key)
{
    node_pointer p = head->rlink;
    while (p != head && p->item != key)
        p = p->rlink;
    return p == head ? NULL : p;
}

void display(node_pointer head)
{
    node_pointer p;
    if (head->rlink == head && head->llink == head) {
        printf("List is empty\n");
        return;
    }
    printf("Forward : ");
    for (p = head->rlink; p != head; p = p->rlink)
        printf("%d ", p->item);
    printf("\nBackward: ");
    for (p = head->llink; p != head; p = p->llink)
        printf("%d ", p->item);
    printf("\n");
}

void report(node_pointer head)
{
    display(head);
    if (verify(head))
        printf("verify: OK\n");
    else
        printf("verify: FAILED\n");
}

int main()
{
    node_pointer head = (struct node*)malloc(sizeof(struct node)), p;
    int choice, x, key;
    if (head == NULL) {
        printf("Out of memory\n");
        return 1;
    }
    head->llink = head;
    head->rlink = head;
    head->item = 0;
    do {
        printf("\n1.Insert at end\n2.Insert after key\n3.Delete key\n4.Try deleting head\n5.Delete everything\n6.Display\n7.Verify\n8.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1)
            break;
        switch (choice) {
        case 1:
            printf("Value: ");
            scanf("%d", &x);
            p = (struct node*)malloc(sizeof(struct node));
            if (p == NULL)
                return 1;
            p->item = x;
            dinsert(head->llink, p);
            report(head);
            break;
        case 2:
            printf("Key and value: ");
            scanf("%d %d", &key, &x);
            p = find(head, key);
            if (p == NULL)
                printf("Key %d not found\n", key);
            else {
                node_pointer q = (struct node*)malloc(sizeof(struct node));
                if (q == NULL)
                    return 1;
                q->item = x;
                dinsert(p, q);
                report(head);
            }
            break;
        case 3:
            printf("Key: ");
            scanf("%d", &key);
            p = find(head, key);
            if (p == NULL)
                printf("Key %d not found\n", key);
            else {
                ddelete(head, p);
                report(head);
            }
            break;
        case 4:
            ddelete(head, head);
            report(head);
            break;
        case 5:
            while (head->rlink != head)
                ddelete(head, head->rlink);
            report(head);
            break;
        case 6:
            display(head);
            break;
        case 7:
            if (verify(head))
                printf("verify: OK\n");
            else
                printf("verify: FAILED\n");
            break;
        case 8:
            break;
        default:
            printf("Invalid choice\n");
        }
    } while (choice != 8);
    while (head->rlink != head)
        ddelete(head, head->rlink);
    free(head);
    return 0;
}
