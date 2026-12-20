#include <stdio.h>
#include <stdlib.h>

//Ques3

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;


} Node;

Node *createNode(int data){
 Node *newNode=malloc(sizeof(Node));
 newNode->data=data;
 newNode->left=NULL;
 newNode->right=NULL;
 return newNode;

}

Node *insert(Node *root, int data){
if(data<=root->data){
    root->left=insert(root->left,data);
}else{
root->right=insert(root->right,data);
}
return root;

}

void inorder(Node *root){
inorder(root->left);
printf("%d",root->data);
inorder(root->right);
}



int main(){
FILE *file=fopen("data.txt","r");
Node *root=NULL;
int vertexCount,value;
fscanf(file,"%d",&vertexCount);
for(int i=0;i<vertexCount;i++){
    fscanf(file,"%d",&value);
    root=insert(root,value);
}

inorder(root);
printf("\n");
for(int i=vertexCount-1;i>=0;i--){
    printf(root->data);
}

}







