// hash_table.h
#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#define HASH_TABLE_SIZE 1009 // Prime number for good distribution

typedef enum {
    ORDER_CONFIRMED,
    ORDER_PREPARING,
    ORDER_READY,
    ORDER_SERVED
} OrderStatus;

typedef struct Order {
    int order_id;
    int booking_id;
    char* items_json; // e.g., "[{\"item\":\"Biryani\",\"qty\":2}]"
    OrderStatus status;
    double total_amount;
} Order;

typedef struct HashNode {
    int key; // e.g., order_id or booking_id
    void* data; // generic pointer (cast to Order*, BookingNode*, etc.)
    struct HashNode* next;
} HashNode;

typedef struct {
    HashNode* buckets[HASH_TABLE_SIZE];
} HashTable;

HashTable* create_hash_table();
unsigned int hash(int key);
void ht_insert(HashTable* ht, int key, void* data);
void* ht_search(HashTable* ht, int key);
void ht_delete(HashTable* ht, int key);
void free_hash_table(HashTable* ht);

#endif // HASH_TABLE_H