#include <stdio.h>
#include <stdlib.h>

// --- Color Enum ---
typedef enum { RED, BLACK } Color;

// --- Node Structure ---
typedef struct Node {
    int key;
    Color color;
    struct Node *left, *right, *parent;
} Node;

// --- Tree Root ---
Node *root = NULL;

// --- Create Node ---
Node* createNode(int key) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->key = key;
    node->color = RED;
    node->left = node->right = node->parent = NULL;
    return node;
}

// --- Search ---
Node* search(int key) {
    Node* current = root;
    while (current != NULL) {
        if (key == current->key)
            return current;
        else if (key < current->key)
            current = current->left;
        else
            current = current->right;
    }
    return NULL;
}

// --- Left Rotate ---
void leftRotate(Node* x) {
    Node* y = x->right;
    x->right = y->left;

    if (y->left != NULL)
        y->left->parent = x;

    y->parent = x->parent;

    if (x->parent == NULL)
        root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;

    y->left = x;
    x->parent = y;
}

// --- Right Rotate ---
void rightRotate(Node* y) {
    Node* x = y->left;
    y->left = x->right;

    if (x->right != NULL)
        x->right->parent = y;

    x->parent = y->parent;

    if (y->parent == NULL)
        root = x;
    else if (y == y->parent->left)
        y->parent->left = x;
    else
        y->parent->right = x;

    x->right = y;
    y->parent = x;
}

// --- Insert Fixup ---
void insertFixup(Node* z) {
    while (z->parent != NULL && z->parent->color == RED) {

        if (z->parent == z->parent->parent->left) {
            Node* y = z->parent->parent->right;

            if (y != NULL && y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->right) {
                    z = z->parent;
                    leftRotate(z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rightRotate(z->parent->parent);
            }

        } else {
            Node* y = z->parent->parent->left;

            if (y != NULL && y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->left) {
                    z = z->parent;
                    rightRotate(z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                leftRotate(z->parent->parent);
            }
        }
    }

    root->color = BLACK;
}

// --- Insert ---
void insert(int key) {
    Node* z = createNode(key);
    Node* y = NULL;
    Node* x = root;

    while (x != NULL) {
        y = x;
        if (z->key < x->key)
            x = x->left;
        else
            x = x->right;
    }

    z->parent = y;

    if (y == NULL)
        root = z;
    else if (z->key < y->key)
        y->left = z;
    else
        y->right = z;

    insertFixup(z);
}

// --- Transplant ---
void transplant(Node* u, Node* v) {
    if (u->parent == NULL)
        root = v;
    else if (u == u->parent->left)
        u->parent->left = v;
    else
        u->parent->right = v;

    if (v != NULL)
        v->parent = u->parent;
}

// --- Minimum ---
Node* treeMinimum(Node* x) {
    while (x->left != NULL)
        x = x->left;
    return x;
}

// --- Delete Fixup ---
void deleteFixup(Node* x) {
    while (x != root && (x == NULL || x->color == BLACK)) {

        if (x != NULL && x == x->parent->left) {
            Node* w = x->parent->right;

            if (w != NULL && w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                leftRotate(x->parent);
                w = x->parent->right;
            }

            if ((w->left == NULL || w->left->color == BLACK) &&
                (w->right == NULL || w->right->color == BLACK)) {

                w->color = RED;
                x = x->parent;

            } else {
                if (w->right == NULL || w->right->color == BLACK) {
                    if (w->left != NULL)
                        w->left->color = BLACK;

                    w->color = RED;
                    rightRotate(w);
                    w = x->parent->right;
                }

                w->color = x->parent->color;
                x->parent->color = BLACK;

                if (w->right != NULL)
                    w->right->color = BLACK;

                leftRotate(x->parent);
                x = root;
            }

        } else if (x != NULL) {

            Node* w = x->parent->left;

            if (w != NULL && w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                rightRotate(x->parent);
                w = x->parent->left;
            }

            if ((w->right == NULL || w->right->color == BLACK) &&
                (w->left == NULL || w->left->color == BLACK)) {

                w->color = RED;
                x = x->parent;

            } else {
                if (w->left == NULL || w->left->color == BLACK) {
                    if (w->right != NULL)
                        w->right->color = BLACK;

                    w->color = RED;
                    leftRotate(w);
                    w = x->parent->left;
                }

                w->color = x->parent->color;
                x->parent->color = BLACK;

                if (w->left != NULL)
                    w->left->color = BLACK;

                rightRotate(x->parent);
                x = root;
            }

        } else {
            break;
        }
    }

    if (x != NULL)
        x->color = BLACK;
}

// --- Delete ---
void deleteNode(int key) {
    Node* z = search(key);
    if (z == NULL) return;

    Node* y = z;
    Color yOriginalColor = y->color;
    Node* x;

    if (z->left == NULL) {
        x = z->right;
        transplant(z, z->right);
    }
    else if (z->right == NULL) {
        x = z->left;
        transplant(z, z->left);
    }
    else {
        y = treeMinimum(z->right);
        yOriginalColor = y->color;
        x = y->right;

        if (y->parent == z) {
            if (x != NULL) x->parent = y;
        } else {
            transplant(y, y->right);
            y->right = z->right;
            if (y->right != NULL)
                y->right->parent = y;
        }

        transplant(z, y);
        y->left = z->left;
        if (y->left != NULL)
            y->left->parent = y;

        y->color = z->color;
    }

    if (yOriginalColor == BLACK)
        deleteFixup(x);

    free(z);
}

// --- Inorder Print ---
void inorder(Node* node) {
    if (node == NULL) {
        printf("Nil ");
        return;
    }

    inorder(node->left);
    printf("%d-%c ", node->key, node->color == RED ? 'R' : 'B');
    inorder(node->right);
}

// --- Print Tree ---
void printTree() {
    inorder(root);
    printf("\n");
}

// --- Main ---
int main() {
    int choice, key;

    while (1) {
        printf("\n--- Red Black Tree Menu ---\n");
        printf("1. Insert\n2. Delete\n3. Search\n4. Print\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter key: ");
                scanf("%d", &key);
                insert(key);
                printTree();
                break;

            case 2:
                printf("Enter key: ");
                scanf("%d", &key);
                deleteNode(key);
                printTree();
                break;
/*
            case 3: {
                printf("Enter key: ");
                scanf("%d", &key);
                Node* res = search(key);

                if (res != NULL)
                    printf("Found %d-%c\n", res->key, res->color == RED ? 'R' : 'B');
                else
                    printf("Not found\n");

                printTree();
                break;
            }*/

            case 3: {
                    printf("Enter key: ");
                    scanf("%d", &key);
                    Node* res = search(key);

                    if (res != NULL)
                        printf("Y\n");
                    else
                        printf("N\n");

                    break;
                }

            case 4:
                printTree();
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}