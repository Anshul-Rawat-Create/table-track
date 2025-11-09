// order.h
#ifndef ORDER_H
#define ORDER_H

#include "hash_table.h"

// Already declared in hash_table.h, but redeclare for clarity
// typedef enum { ... } OrderStatus;

// Create a new order and store in hash table
Order* create_order_record(int order_id, int booking_id, const char* items_json);

// Update order status (used by staff)
int update_order_in_hash(HashTable* order_table, int order_id, OrderStatus new_status);

// Retrieve current status
OrderStatus get_order_status_from_hash(HashTable* order_table, int order_id);

#endif // ORDER_H