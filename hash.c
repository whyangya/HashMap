#include<stdio.h>
#include<stdlib.h>
#include<limits.h>

#define HASH_SIZE 20000
#define EMPTY INT_MIN

typedef struct{
    int key;
    int value;
}HashNode;

typedef struct{
    HashNode*table;
    int size;
}HashMap;

int hash(int key,int size){
    int h=key%size;
    return h<0?h+size:h;
}

HashMap* initHashMap(int size){
    HashMap*map=(HashMap*)malloc(sizeof(HashMap));
    map->table=(HashNode*)malloc(size*sizeof(HashNode));
    map->size=size;

    for(int i=0;i<size;i++){
        map->table[i].key=EMPTY;
        map->table[i].value=0;
    }
    return map;
}

int get(HashMap*map,int key){
    int index=hash(key,map->size);
    int startIndex=index;

    while(map->table[index].key!=EMPTY){
        if(map->table[index].key==key){
            return map->table[index].value;
        }
        index=(index+1)%map->size;
        if(index==startIndex){
            break;
        }
    }
    return -1;
}

void freeHashMap(HashMap*map){
    free(map->table);
    free(map);
}

void put(HashMap*map,int key,int value){
    int index=hash(key,map->size);

    while(map->table[index].key!=EMPTY&&map->table[index].key!=key){
        index=(index+1)%map->size;
    }

    map->table[index].key=key;
    map->table[index].value=value;
}

int* twoSum(int* nums, int numsSize, int target, int* returnSize ) {
    int*result=(int*)malloc(2*sizeof(int));
    *returnSize=2;
    HashMap*map=initHashMap(HASH_SIZE);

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

    *returnSize=0;
    freeHashMap(map);
    free(result);
    return NULL;
}