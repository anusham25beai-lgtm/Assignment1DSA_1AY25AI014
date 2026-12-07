#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 50

typedef enum { head, entry } tagfield;
typedef struct matrix_node *matrix_pointer;
typedef struct {
    int row;
    int col;
    int value;
} entry_node;
struct matrix_node {
    matrix_pointer down;
    matrix_pointer right;
    tagfield tag;
    union {
        matrix_pointer next;
        entry_node entry;
    } u;
};

matrix_pointer hdnode[MAX_SIZE];
int allocated = 0;

matrix_pointer new_node(void)
{
    matrix_pointer p = (matrix_node*)malloc(sizeof(struct matrix_node));
    if (p == NULL) {
        printf("Out of memory\n");
        exit(1);
    }
    p->down = p;
    p->right = p;
    allocated++;
    return p;
}

matrix_pointer mread(void)
{
    int num_rows, num_cols, num_terms, num_heads, i, row, col, value, current_row;
    matrix_pointer temp, last, node;
    if (scanf("%d %d %d", &num_rows, &num_cols, &num_terms) != 3) {
        printf("Invalid input\n");
        exit(1);
    }
    num_heads = num_cols > num_rows ? num_cols : num_rows;
    if (num_rows < 1 || num_cols < 1 || num_heads > MAX_SIZE) {
        printf("Invalid matrix size\n");
        exit(1);
    }
    node = new_node();
    node->tag = entry;
    node->u.entry.row = num_rows;
    node->u.entry.col = num_cols;
    node->u.entry.value = num_terms;
    for (i = 0; i < num_heads; i++) {
        temp = new_node();
        temp->tag = head;
        temp->u.next = temp;
        hdnode[i] = temp;
    }
    current_row = 0;
    last = hdnode[0];
    for (i = 0; i < num_terms; i++) {
        if (scanf("%d %d %d", &row, &col, &value) != 3 || row < current_row || row >= num_rows || col < 0 || col >= num_cols) {
            printf("Invalid term\n");
            exit(1);
        }
        if (row > current_row) {
            last->right = hdnode[current_row];
            current_row = row;
            last = hdnode[row];
        }
        temp = new_node();
        temp->tag = entry;
        temp->u.entry.row = row;
        temp->u.entry.col = col;
        temp->u.entry.value = value;
        last->right = temp;
        last = temp;
        hdnode[col]->u.next->down = temp;
        hdnode[col]->u.next = temp;
    }
    last->right = hdnode[current_row];
    for (i = 0; i < num_cols; i++)
        hdnode[i]->u.next->down = hdnode[i];
    for (i = 0; i < num_heads - 1; i++)
        hdnode[i]->u.next = hdnode[i + 1];
    hdnode[num_heads - 1]->u.next = node;
    node->right = hdnode[0];
    return node;
}

void mwrite(matrix_pointer node)
{
    int i, j, rows = node->u.entry.row, cols = node->u.entry.col;
    matrix_pointer p;
    for (i = 0; i < rows; i++) {
        p = hdnode[i]->right;
        for (j = 0; j < cols; j++) {
            if (p != hdnode[i] && p->u.entry.col == j) {
                printf("%5d", p->u.entry.value);
                p = p->right;
            } else
                printf("%5d", 0);
        }
        printf("\n");
    }
}

void column_sums(matrix_pointer node)
{
    int j, sum, cols = node->u.entry.col;
    matrix_pointer p;
    for (j = 0; j < cols; j++) {
        sum = 0;
        for (p = hdnode[j]->down; p != hdnode[j]; p = p->down)
            sum += p->u.entry.value;
        printf("Column %d sum = %d\n", j, sum);
    }
}

void mfree(matrix_pointer node)
{
    int i, heads = node->u.entry.row > node->u.entry.col ? node->u.entry.row : node->u.entry.col;
    matrix_pointer p, next;
    for (i = 0; i < heads; i++) {
        for (p = hdnode[i]->right; p != hdnode[i]; p = next) {
            next = p->right;
            free(p);
        }
        free(hdnode[i]);
    }
    free(node);
}

int main()
{
    matrix_pointer node;
    int rows, cols, terms, expected;
    printf("Enter rows cols terms, then the triples (row col value):\n");
    node = mread();
    rows = node->u.entry.row;
    cols = node->u.entry.col;
    terms = node->u.entry.value;
    printf("\nMatrix:\n");
    mwrite(node);
    expected = (rows > cols ? rows : cols) + terms + 1;
    printf("\nNodes allocated = %d\n", allocated);
    printf("max(rows, cols) + terms + 1 = %d\n", expected);
    if (allocated == expected)
        printf("Node count matches\n");
    else
        printf("Node count does not match\n");
    printf("\n");
    column_sums(node);
    mfree(node);
    return 0;
}
