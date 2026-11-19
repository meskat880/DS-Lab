#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 10000

// --- Array Stack ---
int stack[SIZE];
int top = -1;

void pushArrayStack(int value) {
    if (top == SIZE - 1) return;
    top++;
    stack[top] = value;
}

int popArrayStack() {
    if (top == -1) return -1;
    int val = stack[top];
    top--;
    return val;
}

void displayArrayStack() {
    printf("Array Stack: ");
    if (top == -1) {
        printf("Empty\n");
    } else {
        for (int i = top; i >= 0; i--) {
            printf("%d%s", stack[i], i == 0 ? "" : " ");
        }
        printf("\n");
    }
}

// --- Array Queue ---
int queue[SIZE];
int front = -1;
int rear = -1;

void enqueueArray(int value) {
    if (rear == SIZE - 1) return;
    if (front == -1) {
        front = 0;
    }
    rear++;
    queue[rear] = value;
}

int dequeueArray() {
    if (front == -1 || front > rear) return -1;
    int val = queue[front];
    front++;
    if (front > rear) {
        front = rear = -1;
    }
    return val;
}

void displayArrayQueue() {
    printf("Array Queue: ");
    if (front == -1) {
        printf("Empty\n");
    } else {
        for (int i = front; i <= rear; i++) {
            printf("%d%s", queue[i], i == rear ? "" : " ");
        }
        printf("\n");
    }
}

// --- Linked List Implementations ---
typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *lStackTop = NULL;
Node *lQueueFront = NULL;
Node *lQueueRear = NULL;

void pushLinkedStack(int value) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = lStackTop;
    lStackTop = newNode;
}

int popLinkedStack() {
    if (lStackTop == NULL) return -1;
    Node *temp = lStackTop;
    int val = temp->data;
    lStackTop = lStackTop->next;
    free(temp);
    return val;
}

void displayLinkedStack() {
    printf("Linked Stack: ");
    if (lStackTop == NULL) {
        printf("Empty\n");
    } else {
        Node *curr = lStackTop;
        while (curr != NULL) {
            printf("%d%s", curr->data, curr->next == NULL ? "" : " ");
            curr = curr->next;
        }
        printf("\n");
    }
}

void enqueueLinked(int value) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;
    if (lQueueRear == NULL) {
        lQueueFront = lQueueRear = newNode;
    } else {
        lQueueRear->next = newNode;
        lQueueRear = newNode;
    }
}

int dequeueLinked() {
    if (lQueueFront == NULL) return -1;
    Node *temp = lQueueFront;
    int val = temp->data;
    lQueueFront = lQueueFront->next;
    if (lQueueFront == NULL) {
        lQueueRear = NULL;
    }
    free(temp);
    return val;
}

void displayLinkedQueue() {
    printf("Linked Queue: ");
    if (lQueueFront == NULL) {
        printf("Empty\n");
    } else {
        Node *curr = lQueueFront;
        while (curr != NULL) {
            printf("%d%s", curr->data, curr->next == NULL ? "" : " ");
            curr = curr->next;
        }
        printf("\n");
    }
}

// --- Main Driver ---
int main(void) {
    int n, q, x;
    char op[10];

    scanf("%d %d", &n, &q);

    for (int i = 0; i < n; i++) {
        scanf("%d", &x);
        enqueueArray(x);
        enqueueLinked(x);
    }

    for (int i = 0; i < q; i++) {
        scanf("%s", op);

        if (strcmp(op, "ADD") == 0) {
            scanf("%d", &x);
            enqueueArray(x);
            enqueueLinked(x);
        }
        else if (strcmp(op, "SERVE") == 0) {
            if (front == -1 || front > rear) {
                printf("SERVE: Not Possible\n");
            } else {
                pushArrayStack(dequeueArray());
                pushLinkedStack(dequeueLinked());
            }
        }
        else if (strcmp(op, "REOPEN") == 0) {
            if (top == -1) {
                printf("REOPEN: Not Possible\n");
            } else {
                enqueueArray(popArrayStack());
                enqueueLinked(popLinkedStack());
            }
        }
    }

    displayArrayQueue();
    displayLinkedQueue();
    displayArrayStack();
    displayLinkedStack();

    return 0;
}
