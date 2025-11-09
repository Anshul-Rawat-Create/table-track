// priority_queue.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/priority_queue.h"

int compare_booking_priority(const BookingNode* a, const BookingNode* b) {
    if (a->is_vip != b->is_vip)
        return a->is_vip - b->is_vip; // VIP (1) > Regular (0)
    return (a->scheduled_time < b->scheduled_time) ? 1 : -1; // Earlier time = higher priority
}

void pq_swap(BookingNode** a, BookingNode** b) {
    BookingNode* temp = *a;
    *a = *b;
    *b = temp;
}

void pq_heapify_up(PriorityQueue* pq, int index) {
    if (index == 0) return;
    int parent = (index - 1) / 2;
    if (compare_booking_priority(pq->heap[index], pq->heap[parent]) > 0) {
        pq_swap(&pq->heap[index], &pq->heap[parent]);
        pq_heapify_up(pq, parent);
    }
}

void pq_heapify_down(PriorityQueue* pq, int index) {
    int largest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < pq->size && compare_booking_priority(pq->heap[left], pq->heap[largest]) > 0)
        largest = left;
    if (right < pq->size && compare_booking_priority(pq->heap[right], pq->heap[largest]) > 0)
        largest = right;

    if (largest != index) {
        pq_swap(&pq->heap[index], &pq->heap[largest]);
        pq_heapify_down(pq, largest);
    }
}

PriorityQueue* create_priority_queue(int capacity) {
    PriorityQueue* pq = (PriorityQueue*)malloc(sizeof(PriorityQueue));
    pq->heap = (BookingNode**)malloc(capacity * sizeof(BookingNode*));
    pq->capacity = capacity;
    pq->size = 0;
    return pq;
}

void pq_insert(PriorityQueue* pq, int booking_id, int user_id, int hotel_id, const char* time_slot, int is_vip, long long scheduled_time) {
    if (pq->size >= pq->capacity) return; // or realloc

    BookingNode* node = (BookingNode*)malloc(sizeof(BookingNode));
    node->booking_id = booking_id;
    node->user_id = user_id;
    node->hotel_id = hotel_id;
    strncpy(node->time_slot, time_slot, sizeof(node->time_slot) - 1);
    node->is_vip = is_vip;
    node->checked_in = 0;
    node->scheduled_time = scheduled_time;
    node->next = NULL;

    pq->heap[pq->size] = node;
    pq_heapify_up(pq, pq->size);
    pq->size++;
}

BookingNode* pq_extract_max(PriorityQueue* pq) {
    if (pq->size == 0) return NULL;
    BookingNode* max = pq->heap[0];
    pq->heap[0] = pq->heap[pq->size - 1];
    pq->size--;
    if (pq->size > 0)
        pq_heapify_down(pq, 0);
    return max;
}

int pq_is_empty(PriorityQueue* pq) {
    return pq->size == 0;
}

void free_priority_queue(PriorityQueue* pq) {
    for (int i = 0; i < pq->size; i++) {
        free(pq->heap[i]);
    }
    free(pq->heap);
    free(pq);
}