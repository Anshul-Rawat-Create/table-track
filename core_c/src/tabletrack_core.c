// tabletrack_core.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../include/tabletrack.h"

// Global system state (in production, encapsulate in a struct)
Queue* regular_queue = NULL;
PriorityQueue* vip_queue = NULL;
MinHeap* reservation_heap = NULL;
HashTable* booking_table = NULL;
HashTable* order_table = NULL;
int global_booking_id = 1000;
int global_order_id = 5000;

void init_tabletrack_system() {
    regular_queue = create_queue();
    vip_queue = create_priority_queue(100);
    reservation_heap = create_min_heap(200);
    booking_table = create_hash_table();
    order_table = create_hash_table();
}

int book_table(int hotel_id, const char* time_slot, int is_vip, int user_id) {
    // Convert time_slot to timestamp (format: "YYYY-MM-DD HH:MM")
    struct tm tm = {0};
    int year, month, day, hour, min;
    if (sscanf(time_slot, "%d-%d-%d %d:%d", &year, &month, &day, &hour, &min) != 5) {
        return -1; // Invalid format
    }
    tm.tm_year = year - 1900;
    tm.tm_mon = month - 1;
    tm.tm_mday = day;
    tm.tm_hour = hour;
    tm.tm_min = min;
    tm.tm_sec = 0;
    tm.tm_isdst = -1; // Let mktime figure out DST
    long long ts = mktime(&tm);

    if (!is_slot_available(reservation_heap, ts, hotel_id)) {
        return -1; // Slot not available
    }

    int bid = global_booking_id++;
    heap_insert(reservation_heap, ts, hotel_id);

    BookingNode* node = (BookingNode*)malloc(sizeof(BookingNode));
    node->booking_id = bid;
    node->user_id = user_id;
    node->hotel_id = hotel_id;
    strncpy(node->time_slot, time_slot, sizeof(node->time_slot) - 1);
    node->is_vip = is_vip;
    node->checked_in = 0;
    node->scheduled_time = ts;
    node->next = NULL;

    ht_insert(booking_table, bid, node);

    if (is_vip) {
        pq_insert(vip_queue, bid, user_id, hotel_id, time_slot, is_vip, ts);
    } else {
        enqueue(regular_queue, bid, user_id, hotel_id, time_slot, is_vip, ts);
    }

    return bid;
}

void auto_cancel_late_bookings() {
    time_t now = time(NULL);
    // Note: This is simplified. In reality, you'd scan all bookings.
    // For demo, just show logic.
}

int create_order(int booking_id, const char* items_json) {
    BookingNode* booking = (BookingNode*)ht_search(booking_table, booking_id);
    if (!booking) return -1;
    int oid = global_order_id++;
    Order* order = create_order_record(oid, booking_id, items_json);
    ht_insert(order_table, oid, order);
    return oid;
}

OrderStatus get_order_status(int order_id) {
    return get_order_status_from_hash(order_table, order_id);
}

int update_order_status(int order_id, OrderStatus new_status) {
    return update_order_in_hash(order_table, order_id, new_status);
}