#include <stdio.h>

#define MEMORY_SIZE 12
#define MAX_STACKS 10

int memory[MEMORY_SIZE];
int top[MAX_STACKS];
int boundary[MAX_STACKS + 1];
int n;

void show()
{
    int i, s, used;
    printf("index    : ");
    for (i = 0; i < MEMORY_SIZE; i++)
        printf("%3d", i);
    printf("\nmemory   : ");
    for (i = 0; i < MEMORY_SIZE; i++) {
        used = 0;
        for (s = 0; s < n; s++)
            if (i > boundary[s] && i <= top[s])
                used = 1;
        if (used)
            printf("%3d", memory[i]);
        else
            printf("  .");
    }
    printf("\ntop      : ");
    for (i = 0; i < n; i++)
        printf("%3d", top[i]);
    printf("\nboundary : ");
    for (i = 0; i <= n; i++)
        printf("%3d", boundary[i]);
    printf("\n");
}

int stack_full(int i)
{
    int j, k, t;
    for (j = i + 1; j < n; j++) {
        if (top[j] < boundary[j + 1]) {
            for (k = j; k > i; k--) {
                for (t = top[k]; t > boundary[k]; t--)
                    memory[t + 1] = memory[t];
                boundary[k]++;
                top[k]++;
            }
            printf("Free space found on the right: shifted stacks %d to %d right\n", i + 1, j);
            return 1;
        }
    }
    for (j = i - 1; j >= 0; j--) {
        if (top[j] < boundary[j + 1]) {
            for (k = j + 1; k <= i; k++) {
                for (t = boundary[k] + 1; t <= top[k]; t++)
                    memory[t - 1] = memory[t];
                boundary[k]--;
                top[k]--;
            }
            printf("Free space found on the left: shifted stacks %d to %d left\n", j + 1, i);
            return 1;
        }
    }
    return 0;
}

void add(int i, int item)
{
    if (top[i] == boundary[i + 1] && !stack_full(i)) {
        printf("memory full\n");
        return;
    }
    memory[++top[i]] = item;
    printf("pushed %d on stack %d\n", item, i);
}

void pop(int i)
{
    if (top[i] == boundary[i]) {
        printf("stack %d is empty\n", i);
        return;
    }
    printf("deleted %d from stack %d\n", memory[top[i]], i);
    top[i]--;
}

int main()
{
    int i, choice, item;
    printf("Number of stacks: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_STACKS) {
        printf("Invalid number of stacks\n");
        return 1;
    }
    for (i = 0; i < n; i++)
        top[i] = boundary[i] = (MEMORY_SIZE / n) * i - 1;
    boundary[n] = MEMORY_SIZE - 1;
    show();
    do {
        printf("\n1.Add\n2.Delete\n3.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1)
            break;
        if (choice == 1) {
            printf("Stack number and item: ");
            scanf("%d %d", &i, &item);
            if (i < 0 || i >= n)
                printf("Invalid stack number\n");
            else
                add(i, item);
            show();
        } else if (choice == 2) {
            printf("Stack number: ");
            scanf("%d", &i);
            if (i < 0 || i >= n)
                printf("Invalid stack number\n");
            else
                pop(i);
            show();
        }
    } while (choice != 3);
    return 0;
}
