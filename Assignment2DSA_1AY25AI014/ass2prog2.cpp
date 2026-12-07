#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    char name[30];
} Job;

Job *q;
int front = 0, rear = 0, cap = 4;

void showState()
{
    int i;
    printf("front=%d rear=%d capacity=%d\n", front, rear, cap);
    printf("array: ");
    for (i = 0; i < cap; i++) {
        if (q[i].id == 0)
            printf("[-] ");
        else
            printf("[%d:%s] ", q[i].id, q[i].name);
    }
    printf("\n");
}

void grow()
{
    int i, k = 0;
    int newcap = cap * 2;
    Job *nq = (Job*)calloc(newcap, sizeof(Job));
    if (nq == NULL) {
        printf("Out of memory\n");
        exit(1);
    }
    if (front < rear) {
        printf("Queue full, not wrapped around: ");
        for (i = front + 1; i <= rear; i++)
            nq[++k] = q[i];
    } else {
        printf("Queue full, wrapped around: ");
        for (i = front + 1; i < cap; i++)
            nq[++k] = q[i];
        for (i = 0; i <= rear; i++)
            nq[++k] = q[i];
    }
    printf("capacity doubled from %d to %d\n", cap, newcap);
    free(q);
    q = nq;
    front = 0;
    rear = k;
    cap = newcap;
}

void addJob()
{
    Job j;
    printf("Job id: ");
    scanf("%d", &j.id);
    printf("Job name: ");
    scanf("%29s", j.name);
    if (j.id <= 0) {
        printf("Job id must be positive\n");
        return;
    }
    rear = (rear + 1) % cap;
    q[rear] = j;
    printf("Added job %d (%s)\n", j.id, j.name);
    if ((rear + 1) % cap == front)
        grow();
    showState();
}

void processJob()
{
    if (front == rear) {
        printf("Queue is empty\n");
        return;
    }
    front = (front + 1) % cap;
    printf("Processed job %d (%s)\n", q[front].id, q[front].name);
    q[front].id = 0;
    q[front].name[0] = 0;
    showState();
}

void display()
{
    int i;
    if (front == rear) {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue (front to rear): ");
    for (i = front; i != rear;) {
        i = (i + 1) % cap;
        printf("%d:%s ", q[i].id, q[i].name);
    }
    printf("\n");
}

int main()
{
    int choice;
    q = (Job*)calloc(cap, sizeof(Job));
    if (q == NULL) {
        printf("Out of memory\n");
        return 1;
    }
    do {
        printf("\n1.Add job\n2.Process job\n3.Display queue\n4.Show front, rear and capacity\n5.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1)
            break;
        switch (choice) {
        case 1: addJob(); break;
        case 2: processJob(); break;
        case 3: display(); break;
        case 4: showState(); break;
        case 5: break;
        default: printf("Invalid choice\n");
        }
    } while (choice != 5);
    free(q);
    return 0;
}
