// hash_table.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/hash_table.h"

unsigned int hash(int key) {
    return key % HASH_TABLE_SIZE;
}

HashTable* create_hash_table() {
    HashTable* ht = (HashTable*)malloc(sizeof(HashTable));
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        ht->buckets[i] = NULL;
    }
    return ht;
}

void ht_insert(HashTable* ht, int key, void* data) {
    unsigned int index = hash(key);
    HashNode* newNode = (HashNode*)malloc(sizeof(HashNode));
    newNode->key = key;
    newNode->data = data;
    newNode->next = ht->buckets[index];
    ht->buckets[index] = newNode;
}

void* ht_search(HashTable* ht, int key) {
    unsigned int index = hash(key);
    HashNode* current = ht->buckets[index];
    while (current) {
        if (current->key == key) {
            return current->data;
        }
        current = current->next;
    }
    return NULL;
}

void ht_delete(HashTable* ht, int key) {
    unsigned int index = hash(key);
    HashNode* current = ht->buckets[index];
    HashNode* prev = NULL;
    while (current) {
        if (current->key == key) {
            if (prev) {
                prev->next = current->next;
            } else {
                ht->buckets[index] = current->next;
            }
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void free_hash_table(HashTable* ht) {
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        HashNode* current = ht->buckets[i];
        while (current) {
            HashNode* temp = current;
            current = current->next;
            // Note: does NOT free data (e.g., Order*) — caller must manage
            free(temp);
        }
    }
    free(ht);
}