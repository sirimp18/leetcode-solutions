#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define TABLE_SIZE 20011 // Prime number for hash table size

typedef struct Node {
    int key;
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node* buckets[TABLE_SIZE];
} HashMap;

unsigned int hash(int key) {
    return (unsigned int)(abs(key)) % TABLE_SIZE;
}

void put(HashMap* map, int key, int value) {
    unsigned int index = hash(key);
    Node* current = map->buckets[index];
    
    while (current != NULL) {
        if (current->key == key) {
            current->value = value;
            return;
        }
        current = current->next;
    }
    
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->key = key;
    newNode->value = value;
    newNode->next = map->buckets[index];
    map->buckets[index] = newNode;
}

int get(HashMap* map, int key, bool* found) {
    unsigned int index = hash(key);
    Node* current = map->buckets[index];
    
    while (current != NULL) {
        if (current->key == key) {
            *found = true;
            return current->value;
        }
        current = current->next;
    }
    
    *found = false;
    return -1;
}

void freeMap(HashMap* map) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Node* current = map->buckets[i];
        while (current != NULL) {
            Node* temp = current;
            current = current->next;
            free(temp);
        }
    }
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    *returnSize = 2;
    int* result = (int*)malloc(2 * sizeof(int));
    
    HashMap map = {0};
    
    for (int i = 0; i < numsSize; i++) {
        int complement = target - nums[i];
        bool found = false;
        int compIndex = get(&map, complement, &found);
        
        if (found) {
            result[0] = compIndex;
            result[1] = i;
            freeMap(&map);
            return result;
        }
        
        put(&map, nums[i], i);
    }
    
    freeMap(&map);
    return result;
}