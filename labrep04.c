
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

Node *createNode(int data) {
    Node *newNode = malloc(sizeof(Node));
    if (newNode == NULL) return NULL;
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

Node *insert(Node *root, int data) {
    if (root == NULL) return createNode(data);
    if (data < root->data) root->left = insert(root->left, data);
    else root->right = insert(root->right, data);
    return root;
}

void inorder(Node *root) {
    if (root == NULL) return;
    inorder(root->left);
    printf(" %d", root->data);
    inorder(root->right);
}

void preorder(Node *root) {
    if (root == NULL) return;
    printf(" %d", root->data);
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node *root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    printf(" %d", root->data);
}

int findMin(Node *root) {
    while (root->left != NULL) root = root->left;
    return root->data;
}

int findMax(Node *root) {
    while (root->right != NULL) root = root->right;
    return root->data;
}

int treeHeight(Node *root) {
    if (root == NULL) return -1; // Single-node tree has height 0
    int leftHeight = treeHeight(root->left);
    int rightHeight = treeHeight(root->right);
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

int countLeaves(Node *root) {
    if (root == NULL) return 0;
    if (root->left == NULL && root->right == NULL) return 1;
    return countLeaves(root->left) + countLeaves(root->right);
}

int main(void) {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) return 1;

    int n, value;
    fscanf(file, "%d", &n);

    Node *root = NULL;
    for (int i = 0; i < n; ++i) {
        fscanf(file, "%d", &value);
        root = insert(root, value);
    }
    fclose(file);

    printf("Inorder:");
    inorder(root);
    printf("\nPreorder:");
    preorder(root);
    printf("\nPostorder:");
    postorder(root);

    printf("\nMinimum: %d\n", findMin(root));
    printf("Maximum: %d\n", findMax(root));
    printf("Height: %d\n", treeHeight(root));
    printf("Leaf Nodes: %d\n", countLeaves(root));

    return 0;
}
