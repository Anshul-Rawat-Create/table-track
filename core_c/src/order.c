// order.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/order.h"

Order* create_order_record(int order_id, int booking_id, const char* items_json) {
    Order* order = (Order*)malloc(sizeof(Order));
    order->order_id = order_id;
    order->booking_id = booking_id;
    order->items_json = strdup(items_json);
    order->status = ORDER_CONFIRMED;
    order->total_amount = 0.0; // To be computed later (by Python or pricing logic)
    return order;
}

int update_order_in_hash(HashTable* order_table, int order_id, OrderStatus new_status) {
    Order* order = (Order*)ht_search(order_table, order_id);
    if (order == NULL) return -1;
    order->status = new_status;
    return 0;
}

OrderStatus get_order_status_from_hash(HashTable* order_table, int order_id) {
    Order* order = (Order*)ht_search(order_table, order_id);
    if (order == NULL) return ORDER_CONFIRMED; // default
    return order->status;
}