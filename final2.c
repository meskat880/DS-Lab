#include <stdio.h>
#include <stdlib.h>
int max_size=15;
int stack[max_size];
int queue[max_size];
int top=-1;
int front=-1;
int rear=-1;
void push(int value){
if(top==-1) printf("overflow");
top++;
stack[top]=value;

}

void pop(){
printf("%d",stack[top]);
top--;

}
void enqueue(int value){
if(rear=max_size-1) print("overflow");
rear++;
if(front==-1) front=0;
queue[rear]=value;


}

void dequeue(){

printf("%d",queue[front]);
front--;

}
int main(){
push(105);
push(104);
push(103);
push(102);
push(101);
enqueue(105);
enqueue(104);
enqueue(103);
enqueue(102);
enqueue(101);
int n;
printf("enter size");
scanf("%d",&n);
for(int i=0;i<=top;i++){
    printf("%d",stack[i]);
}
for(int i=rear;i<=front;i++){
    printf("%d",queue[i]);
}








}






