#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node* left;
    struct Node* right;
    int lvl; // height: NULL = -1, leaf = 0
} Node;

Node* getNewNode(int data);
int getLvl(Node* n);
void setLvl(Node* n);
int getBF(Node* n);
Node* rotateLeft(Node* n);
Node* rotateRight(Node* n);
Node* balance(Node* n);
Node* insert(Node* root, int data);
bool search(Node* root, int data);
int findMinVal(Node* root);
int findMaxVal(Node* root);
Node* findMinNode(Node* root);
Node* findMaxNode(Node* root);
int findHeight(Node* root);
void preOrder(Node* root);
void inOrder(Node* root);
void postOrder(Node* root);
Node* maxLeft(Node* i, Node* j);
Node* deleteNode(Node* root, int data);
void freeTree(Node* root);

int main() {
    srand((unsigned int)time(NULL));

    Node* root = NULL;
    int values[] = {50, 30, 20, 40, 70, 60, 80};
    int n = sizeof(values) / sizeof(values[0]);

    for (int i = 0; i < n; i++) {
        root = insert(root, values[i]);
    }

    printf("In-order: ");
    inOrder(root);
    printf("\n");

    printf("Pre-order: ");
    preOrder(root);
    printf("\n");

    printf("Post-order: ");
    postOrder(root);
    printf("\n");

    printf("Height: %d\n", findHeight(root));
    printf("Min: %d, Max: %d\n", findMinVal(root), findMaxVal(root));

    root = deleteNode(root, 20); // leaf
    root = deleteNode(root, 50); // node with two children

    printf("After deleting 20 and 50 (in-order): ");
    inOrder(root);
    printf("\n");
    printf("Height after deletions: %d\n", findHeight(root));

    // Random searches using time.h + srand
    for (int i = 0; i < 5; i++) {
        int target = rand() % 100;
        printf("Random search for %d: %s\n", target, search(root, target) ? "found" : "not found");
    }

    freeTree(root);
    return 0;
}

// CREATE
Node* getNewNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Error: memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->lvl = 0;
    return newNode;
}

int getLvl(Node* n) {
    return (n == NULL) ? -1 : n->lvl;
}

void setLvl(Node* n) {
    if (n != NULL) {
        int leftLvl = getLvl(n->left);
        int rightLvl = getLvl(n->right);
        n->lvl = 1 + (leftLvl > rightLvl ? leftLvl : rightLvl);
    }
}

// Balance factor = height(right) - height(left)
int getBF(Node* n) {
    return (n == NULL) ? 0 : getLvl(n->right) - getLvl(n->left);
}

// ROTATIONS
Node* rotateLeft(Node* n) {
    Node* nRight = n->right;
    Node* nRightLeft = nRight->left;

    nRight->left = n;
    n->right = nRightLeft;

    setLvl(n);
    setLvl(nRight);

    return nRight;
}

Node* rotateRight(Node* n) {
    Node* nLeft = n->left;
    Node* nLeftRight = nLeft->right;

    nLeft->right = n;
    n->left = nLeftRight;

    setLvl(n);
    setLvl(nLeft);

    return nLeft;
}

// BALANCE
Node* balance(Node* n) {
    if (n == NULL) return NULL;

    int bf = getBF(n);

    if (bf > 1) { // right-heavy
        if (getBF(n->right) < 0) { // right-left case
            n->right = rotateRight(n->right);
        }
        n = rotateLeft(n);
    } else if (bf < -1) { // left-heavy
        if (getBF(n->left) > 0) { // left-right case
            n->left = rotateLeft(n->left);
        }
        n = rotateRight(n);
    } else {
        setLvl(n);
    }

    return n;
}

// INSERT
Node* insert(Node* root, int data) {
    if (root == NULL) {
        return getNewNode(data);
    } else if (data < root->data) {
        root->left = insert(root->left, data);
    } else if (data > root->data) {
        root->right = insert(root->right, data);
    } else {
        printf("Duplicate element: %d\n", data);
        return root;
    }

    return balance(root);
}

// SEARCH
bool search(Node* root, int data) {
    if (root == NULL) return false;
    else if (root->data == data) return true;
    else if (data < root->data) return search(root->left, data);
    else return search(root->right, data);
}

// FIND MIN / MAX VALUE
int findMinVal(Node* root) {
    if (root == NULL) {
        printf("Error: empty tree!\n");
        return -1;
    }
    while (root->left != NULL) {
        root = root->left;
    }
    return root->data;
}

int findMaxVal(Node* root) {
    if (root == NULL) {
        printf("Error: empty tree!\n");
        return -1;
    }
    while (root->right != NULL) {
        root = root->right;
    }
    return root->data;
}

// FIND MIN / MAX NODE
Node* findMinNode(Node* root) {
    while (root != NULL && root->left != NULL) {
        root = root->left;
    }
    return root;
}

Node* findMaxNode(Node* root) {
    while (root != NULL && root->right != NULL) {
        root = root->right;
    }
    return root;
}

// TREE HEIGHT
int findHeight(Node* root) {
    return getLvl(root);
}

// TREE TRAVERSALS
void preOrder(Node* root) {
    if (root == NULL) return;
    printf("%d ", root->data);
    preOrder(root->left);
    preOrder(root->right);
}

void inOrder(Node* root) {
    if (root == NULL) return;
    inOrder(root->left);
    printf("%d ", root->data);
    inOrder(root->right);
}

void postOrder(Node* root) {
    if (root == NULL) return;
    postOrder(root->left);
    postOrder(root->right);
    printf("%d ", root->data);
}

// Removes the maximum node from the left subtree and copies its value to i
Node* maxLeft(Node* i, Node* j) {
    if (j->right == NULL) {
        Node* leftChild = j->left;
        i->data = j->data;
        free(j);
        j = leftChild;
    } else {
        j->right = maxLeft(i, j->right);
    }

    return balance(j);
}

// DELETE
Node* deleteNode(Node* root, int data) {
    if (root == NULL) return NULL;

    if (data < root->data) {
        root->left = deleteNode(root->left, data);
    } else if (data > root->data) {
        root->right = deleteNode(root->right, data);
    } else {
        if (root->left == NULL && root->right == NULL) {
            free(root);
            return NULL;
        } else if (root->left == NULL) {
            Node* temp = root->right;
            free(root);
            return balance(temp);
        } else if (root->right == NULL) {
            Node* temp = root->left;
            free(root);
            return balance(temp);
        } else {
            root->left = maxLeft(root, root->left);
        }
    }

    return balance(root);
}

// FREE TREE
void freeTree(Node* root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}
