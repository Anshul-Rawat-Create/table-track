// tabletrack.h
#ifndef TABLETRACK_H
#define TABLETRACK_H

#include "queue.h"
#include "priority_queue.h"
#include "heap.h"
#include "hash_table.h"
#include "order.h"

// Main API function declarations
int book_table(int hotel_id, const char* time_slot, int is_vip, int user_id);
int cancel_booking(int booking_id);
int check_in_customer(int booking_id);
int get_next_customer_to_serve(int hotel_id);
int update_order_status(int order_id, OrderStatus new_status);
OrderStatus get_order_status(int order_id);
void auto_cancel_late_bookings();
int create_order(int booking_id, const char* items_json);
void init_tabletrack_system();

#endif // TABLETRACK_H