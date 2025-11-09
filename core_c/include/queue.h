// queue.h
#ifndef QUEUE_H
#define QUEUE_H

typedef struct BookingNode {
    int booking_id;
    int user_id;
    int hotel_id;
    char time_slot[20]; // "YYYY-MM-DD HH:MM"
    int is_vip;
    int checked_in;
    long long scheduled_time; // Unix timestamp
    struct BookingNode* next;
} BookingNode;

typedef struct {
    BookingNode* front;
    BookingNode* rear;
    int size;
} Queue;

Queue* create_queue();
void enqueue(Queue* q, int booking_id, int user_id, int hotel_id, const char* time_slot, int is_vip, long long scheduled_time);
BookingNode* dequeue(Queue* q);
int is_queue_empty(Queue* q);
void free_queue(Queue* q);

#endif // QUEUE_H