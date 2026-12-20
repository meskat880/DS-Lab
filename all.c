m#include <stdio.h>

void printArray(int array[], int n) {
    for (int i = 0; i < n; ++i) {
        printf("%d", array[i]);
        if (i+1 == n) printf("\n");
        else printf(" ");
    }
}

void swap(int *a, int *b) {
    // a = 20, b = 10
    *a = *a + *b;   // a = 30, b = 10
    *b = *a - *b;   // a = 30, b = 20
    *a = *a - *b;   // a = 10, b = 20
}

void heapify(int array[], int n, int parent) {
    int largest = parent; //: largest means largest value's index
    int left = 2*parent+1;
    int right = 2*parent+2;

    if (left < n && array[left] > array[largest]) {
        largest = left;
    }

    if (right < n && array[right] > array[largest]) {
        largest = right;
    }

    if (largest != parent) {
        swap(&array[parent], &array[largest]);
        heapify(array, n, largest);
    }

}

void heapSort(int array[], int n) {
    for(int i = n/2-1; i >= 0; --i) {
        heapify(array, n, i);
    }

    for (int i = n-1; i > 0; --i) {
        swap(&array[0], &array[i]);
        heapify(array, i, 0);
    }
}

int main(void) {
    FILE *file = fopen("input.txt", "r");

    int n;
    fscanf(file, "%d", &n);

    int array[n];
    for (int i = 0; i < n; ++i) {
        fscanf(file, "%d", &array[i]);
    }
    fclose(file);

    printf("Array: ");
    printArray(array, n);
    heapSort(array, n);
    printf("Sorted Array: ");
    printArray(array, n);



    return 0;
}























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
    if (root == NULL) {
        return createNode(data);
    }

    if (data <= root->data) {
        root->left = insert(root->left, data);
    } else {
        root->right = insert(root->right, data);
    }

    return root;
}

void inorder(Node *root) {
    if (root == NULL) return;

    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void preorder(Node *root) {
    if (root == NULL) return;

    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node *root) {
    if (root == NULL) return;

    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

int treeHeight(Node *root) {

    if (root == NULL) return 0;

    int leftHeight = treeHeight(root->left);
    int rightHeight = treeHeight(root->right);

    if (leftHeight > rightHeight) {
        return leftHeight + 1;
    }

    return rightHeight + 1;
}


int main() {
    FILE *file = fopen("input.txt", "r");

    int vertexCount, value;
    fscanf(file, "%d", &vertexCount);

    Node *root = NULL;

    for (int i = 0; i < vertexCount; ++i) {
        fscanf(file, "%d", &value);
        root = insert(root, value);

    }

    inorder(root);
    printf("\n");
    preorder(root);
    printf("\n");
    postorder(root);
    printf("\n");

    printf("Height: %d\n", treeHeight(root));





    return 0;
}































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

void inorder(Node *root) {
    if (root == NULL) return;

    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}


int main() {
    Node *root = createNode(1);

    root->left = createNode(2);
    root->right = createNode(3);

    root->left->left = createNode(4);
    root->left->right = createNode(5);

    root->left->left->left = createNode(8);
    root->left->left->right = createNode(9);

    root->right->left = createNode(6);
    root->right->right = createNode(7);

    inorder(root);

    return 0;
}













































#include <stdio.h>
#include <stdbool.h>

#define MAX_VERTICES 10

int graph[MAX_VERTICES][MAX_VERTICES];
bool visited[MAX_VERTICES];
int vertexCount;

int stack[MAX_VERTICES];
int top = -1;

void resetStack() {
    top = -1;
}

int isStackEmpty() {
    return top == -1;
}

void push(int value) {
    if (top == MAX_VERTICES - 1) {
    } else {
        top++;
        stack[top] = value;
    }
}

int pop() {
    int retValue = -1;
    if (top == -1) {
    } else {
        retValue = stack[top];
        top--;
    }

    return retValue;
}


void initializeGraph(int vertices) {
    vertexCount = vertices;

    for (int i = 0; i < vertexCount; ++i) {
        for (int j = 0; j < vertexCount; ++j) {
            graph[i][j] = 0;
        }
    }
}

void addEdge(int source, int destination) {
    graph[source][destination] = 1;
}

void displayGraph() {
    for(int i = 0; i < vertexCount; ++i) {
        for (int j = 0; j < vertexCount; ++j) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

void resetVisited() {
    for (int i = 0; i < vertexCount; ++i) {
        visited[i] = false;
    }
}


void dfs(int start) {
    resetStack();
    resetVisited();

    visited[start] = true;
    push(start);

    while(!isStackEmpty()) {
        int current = pop();
        printf("%d ", current);

        for(int neighbor = vertexCount-1; neighbor >= 0 ; --neighbor) {
            if(graph[current][neighbor] == 1 && visited[neighbor] == false) {
                visited[neighbor] = true;
                push(neighbor);
            }

        }
    }

    printf("\n");

}

int main(void) {
    FILE *file = fopen("graph.txt", "r");

    int vertices;
    fscanf(file, "%d", &vertices);
    initializeGraph(vertices);

    int edgeCount;
    fscanf(file, "%d", &edgeCount);

    for (int i = 0; i < edgeCount; ++i) {
        int source, destination;
        fscanf(file, "%d %d", &source, &destination);
        addEdge(source, destination);
        addEdge(destination, source);
    }

    dfs(0);

    // displayGraph();

    return 0;
}


