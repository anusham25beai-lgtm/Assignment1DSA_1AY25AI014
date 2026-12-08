#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    struct Node *left, *right;
} Node;

Node *newNode(int key) {
    Node *n = (Node *)malloc(sizeof(Node));
    if (!n) { 
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }
    n->key = key;
    n->left = n->right = NULL;
    return n;
}

Node *insert(Node *root, int key, int *inserted) {
    if (!root) {
        *inserted = 1;
        return newNode(key);
    }
    if (key == root->key) {
        *inserted = 0;
        return root;
    }
    if (key < root->key) root->left = insert(root->left, key, inserted);
    else root->right = insert(root->right, key, inserted);
    return root;
}

Node *searchRec(Node *root, int key) {
    if (!root || root->key == key) return root;
    if (key < root->key) return searchRec(root->left, key);
    return searchRec(root->right, key);
}

Node *searchIter(Node *root, int key) {
    while (root && root->key != key) {
        if (key < root->key) root = root->left;
        else root = root->right;
    }
    return root;
}

void inorder(Node *root) {
    if (!root) return;
    inorder(root->left);
    printf("%d ", root->key);
    inorder(root->right);
}

Node *minimum(Node *root) {
    while (root && root->left) root = root->left;
    return root;
}

Node *maximum(Node *root) {
    while (root && root->right) root = root->right;
    return root;
}

int height(Node *root) {
    if (!root) return 0;
    int a = height(root->left), b = height(root->right);
    return 1 + (a > b ? a : b);
}

int countNodes(Node *root) {
    if (!root) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}


Node *deleteNode(Node *root, int key, int *found, const char **caseName) {
    if (!root) return NULL;
    if (key < root->key) {
        root->left = deleteNode(root->left, key, found, caseName);
    } else if (key > root->key) {
        root->right = deleteNode(root->right, key, found, caseName);
    } else {
        *found = 1;
        if (!root->left && !root->right) {
            *caseName = "leaf";
            free(root);
            return NULL;
        } else if (!root->left) {
            *caseName = "one child";
            Node *temp = root->right;
            free(root);
            return temp;
        } else if (!root->right) {
            *caseName = "one child";
            Node *temp = root->left;
            free(root);
            return temp;
        } else {
            Node *temp = maximum(root->left);
            root->key = temp->key;
            int dummyFound = 0;
            const char *dummyCase = "";
            root->left = deleteNode(root->left, temp->key, &dummyFound, &dummyCase);
            *caseName = "two children";
        }
    }
    return root;
}

void printTree(Node *root, int space) {
    if (!root) return;
    space += 5;
    printTree(root->right, space);
    printf("\n");
    for (int i = 5; i < space; i++) printf(" ");
    printf("%d\n", root->key);
    printTree(root->left, space);
}


void freeTree(Node *root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}


int readInt(const char *prompt, int *out) {
    printf("%s", prompt);
    if (scanf("%d", out) != 1) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return 0;
    }
    return 1;
}

int main(void) {
    Node *root = NULL;
    int choice, key;

    printf("1 Insert\n2 Search recursive\n3 Search iterative\n4 Delete\n5 Inorder\n6 Minimum\n7 Maximum\n8 Height\n9 Count\n10 Print Tree\n0 Exit\n");

    do {
        if (!readInt("Choice: ", &choice)) {
            printf("Invalid input. Please enter a number.\n");
            choice = -1; 
            continue;
        }

        if (choice == 1) {
            if (!readInt("Key: ", &key)) { printf("Invalid key.\n"); continue; }
            int inserted = 0;
            root = insert(root, key, &inserted);
            printf(inserted ? "Inserted %d\n" : "Duplicate %d rejected\n", key);
        } else if (choice == 2) {
            if (!readInt("Key: ", &key)) { printf("Invalid key.\n"); continue; }
            printf(searchRec(root, key) ? "Found\n" : "Not found\n");
        } else if (choice == 3) {
            if (!readInt("Key: ", &key)) { printf("Invalid key.\n"); continue; }
            printf(searchIter(root, key) ? "Found\n" : "Not found\n");
        } else if (choice == 4) {
            if (!readInt("Key: ", &key)) { printf("Invalid key.\n"); continue; }
            int found = 0;
            const char *caseName = "";
            root = deleteNode(root, key, &found, &caseName);
            if (found) printf("Deleted %d (case: %s)\n", key, caseName);
            else printf("Key not found\n");
        } else if (choice == 5) {
            printf("Inorder: ");
            inorder(root);
            printf("\n");
        } else if (choice == 6) {
            Node *m = minimum(root);
            if (m) printf("Minimum: %d\n", m->key);
            else printf("Tree empty\n");
        } else if (choice == 7) {
            Node *m = maximum(root);
            if (m) printf("Maximum: %d\n", m->key);
            else printf("Tree empty\n");
        } else if (choice == 8) {
            printf("Height: %d\n", height(root));
        } else if (choice == 9) {
            printf("Node count: %d\n", countNodes(root));
        } else if (choice == 10) {
            if (!root) printf("Tree empty\n");
            else printTree(root, 0);
        } else if (choice != 0) {
            printf("Unknown choice.\n");
        }
    } while (choice != 0);

    freeTree(root); 
    return 0;
}
