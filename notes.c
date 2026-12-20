#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node *next;
} Node;

Node *createNode(int data){
    Node *newNode=malloc(sizeof(Node));
    newNode->data=data;
    newNode->next=NULL;
    return newNode;
}


// Node *search(Node *head, int key){
    
//     Node *curr=head;
//     while(curr!=NULL){
//         if(curr->data==key) return curr;
//         curr=curr->next;
//     }
// }

// Node *insertbegin(Node* head, int data){
//     Node *newNode=createNode(data);
//     newNode->next=head;
//     return newNode;
// }

// Node *insertEnd(Node *head, int data){
//     Node *newNode=createNode(data);
//     if(head==NULL) return newNode;
//     Node *curr=head;
//     while(curr->next!=NULL){
//         curr=curr->next;
//     }
//     curr->next=newNode;
//     return head;
// }

// int insertAfter(Node *head, int data, int key){
//     Node *targetNode=search(head, key);
//     Node *newNode=createNode(data);
//     newNode->next=targetNode->next;
//     targetNode->next=newNode;
//     return 1;
// }
// Node *deletebegin(Node *head){
//     Node *Oldhead=head;
//     head=head->next;
//     free(Oldhead);
//     return head;
// }

// Node *deleteNode(Node *head, int key){
    
//     if(head==NULL) return NULL;
//     if(head->data==key) return deletebegin(head);
    
//     Node *prev=head;
//     Node *curr=head->next;
//     while(curr!=NULL && curr->data!=key){
//         prev=curr;
//         curr=curr->next;
//     }
//     if(curr==NULL) return head;
//     prev->next=curr->next;
//     free(curr);
//     return head;
// }


// void display(Node *head){
//     Node *curr=head;
//     while(curr!=NULL){
//     printf("%d ", curr->data);
//     curr=curr->next;
// }}




int size=25;
int stack[size];

int Queue[size];
int front=rear=-1;


// int top=-1;

// void push(int value){
//     if(top==size-1) printf("overflow");
//     top++;
//     stack[top]=value;
// }

// void pop(){
//     if(top=-1) printf("underflow");
//     printf("%d", stack[top]);
//     top--;
// }

// void enque(int value){
//     if(front==size-1) printf("overflow");
//     if(front==-1) front=0;
//     rear++;
//     Queue[rear]=value;
// }
// void dequeue(){
//     if(front=-1) printf("underflow");
//     printf("%d", Queue[front]);
//     front--;
// }

// Node *push(Node *top,int data){
//     //check for top size-1
//     
//     newNode->next=top;
//     top=newNode;
//     return top;
// }

// Node *pop(Node *top){
//     //check if top is Null return underflow
//     Node *temp= top;
//     printf("%d" temp->data);
//     top=top->next;
//     return top;
// }

// Node *enque(Node *front, int data){
//     //check for front
   
//     Node *newNode=createNode(data);
//      if(front==NULL) return newNode;
//     Node *curr=front;
//     while(curr->next!=Null) curr=curr->next;
//     curr->next=newNode;
  
//     return front;
    
// }

// Node *dequeue(Node *front){
//     Node *curr=front;
//     printf("%d", curr->data)
//     front=front->next;
//     free(curr);
//     return front;
    
// }
