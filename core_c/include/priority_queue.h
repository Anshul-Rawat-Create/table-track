// priority_queue.h
#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include "queue.h" // Reuse BookingNode

// Max-heap based priority queue (VIPs have priority = 1, regular = 0)
typedef struct {
    BookingNode** heap;
    int capacity;
    int size;
} PriorityQueue;

PriorityQueue* create_priority_queue(int capacity);
void pq_insert(PriorityQueue* pq, int booking_id, int user_id, int hotel_id, const char* time_slot, int is_vip, long long scheduled_time);
BookingNode* pq_extract_max(PriorityQueue* pq);
int pq_is_empty(PriorityQueue* pq);
void free_priority_queue(PriorityQueue* pq);

// Helper: compare by VIP status, then by time
int compare_booking_priority(const BookingNode* a, const BookingNode* b);

#endif // PRIORITY_QUEUE_H