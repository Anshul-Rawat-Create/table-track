// queue.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/queue.h"

Queue* create_queue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
    return q;
}

void enqueue(Queue* q, int booking_id, int user_id, int hotel_id, const char* time_slot, int is_vip, long long scheduled_time) {
    BookingNode* newNode = (BookingNode*)malloc(sizeof(BookingNode));
    newNode->booking_id = booking_id;
    newNode->user_id = user_id;
    newNode->hotel_id = hotel_id;
    strncpy(newNode->time_slot, time_slot, sizeof(newNode->time_slot) - 1);
    newNode->is_vip = is_vip;
    newNode->checked_in = 0;
    newNode->scheduled_time = scheduled_time;
    newNode->next = NULL;

    if (q->rear == NULL) {
        q->front = q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
    q->size++;
}

BookingNode* dequeue(Queue* q) {
    if (q->front == NULL) return NULL;
    BookingNode* temp = q->front;
    q->front = q->front->next;
    if (q->front == NULL) q->rear = NULL;
    q->size--;
    return temp;
}

int is_queue_empty(Queue* q) {
    return q->front == NULL;
}

void free_queue(Queue* q) {
    while (!is_queue_empty(q)) {
        BookingNode* temp = dequeue(q);
        free(temp);
    }
    free(q);
}