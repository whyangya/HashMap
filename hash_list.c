#include<stdio.h>
#include<stdlib.h>

#define HASH_SIZE 20000

typedef struct Node{
    int key;
    int value;
    struct Node*next;
}Node;

typedef struct{
    Node**buckets;
    int size;
}HashMap;

int hash(int key,int size){
    int h=key%size;
    return h<0?h+size:h;
}

HashMap* initHashMap(int size){
    HashMap*map=(HashMap*)malloc(sizeof(HashMap));
    map->buckets=(Node**)malloc(size*sizeof(Node*));
    map->size=size;

    for(int i=0;i<size;i++){
        map->buckets[i]=NULL;
    }

    return map;
}

int get(HashMap*map,int key){
    int index=hash(key,map->size);

    Node*current=map->buckets[index];
    while(current!=NULL){
        if(current->key==key){
            return current->value;
        }
        current=current->next;
    }
    return -1;
}

void freeHashMap(HashMap*map){
    for(int i=0;i<map->size;i++){
        Node*current=map->buckets[i];
        while(current!=NULL){
            Node*temp=current;
            current=current->next;
            free(temp);
        }
    }
    free(map->buckets);
    free(map);
}

Node* createNode(int key,int value){
    Node*newNode=(Node*)malloc(sizeof(Node));
    newNode->key=key;
    newNode->value=value;
    newNode->next=NULL;
    return newNode;
}

void put(HashMap*map,int key,int value){
    int index=hash(key,map->size);

    if(map->buckets[index]==NULL){
        map->buckets[index]=createNode(key,value);
        return;
    }

    Node*current=map->buckets[index];
    while(current!=NULL){
        if(current->key==key){
            current->value=value;
            return;
        }
        if(current->next==NULL){
            break;
        }
        current=current->next;
    }
    current->next=createNode(key,value);
}

int* twoSum(int* nums, int numsSize, int target, int* returnSize ) {
    HashMap*map=initHashMap(HASH_SIZE);
    int*result=(int*)malloc(2*sizeof(int));
    *returnSize=2;

    for(int i=0;i<numsSize;i++){
        int complement=target-nums[i];
        int complementIndex=get(map,complement);

        if(complementIndex!=-1){
            result[0]=complementIndex;
            result[1]=i;
            freeHashMap(map);
            return result;
        }
        put(map,nums[i],i);
    }
    freeHashMap(map);
    free(result);
    *returnSize=0;
    return NULL;
}