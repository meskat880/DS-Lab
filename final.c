
#include <stdio.h>
#include <stdlib.h>

//question 1

int main(){
int arr[]={1,3,2,4,5,2,3,2};
int key;
printf("enter the key:");
scanf("%d", &key);

int size=sizeof(arr)/sizeof(arr[0]);

int count;
for(int i=0; i<size;i++){
    if(arr[i]==key){
        printf("Key found at %d\n",i);
    }

}
printf("the key was not found");
}
