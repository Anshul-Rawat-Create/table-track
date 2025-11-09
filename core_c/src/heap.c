// heap.c
#include <stdio.h>
#include <stdlib.h>
#include "../include/heap.h"

MinHeap* create_min_heap(int capacity) {
    MinHeap* h = (MinHeap*)malloc(sizeof(MinHeap));
    h->slots = (TimeSlot*)malloc(capacity * sizeof(TimeSlot));
    h->capacity = capacity;
    h->size = 0;
    return h;
}

void heapify_up(MinHeap* h, int i) {
    if (i == 0) return;
    int parent = (i - 1) / 2;
    if (h->slots[i].start_time < h->slots[parent].start_time) {
        TimeSlot temp = h->slots[i];
        h->slots[i] = h->slots[parent];
        h->slots[parent] = temp;
        heapify_up(h, parent);
    }
}

void heapify_down(MinHeap* h, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < h->size && h->slots[left].start_time < h->slots[smallest].start_time)
        smallest = left;
    if (right < h->size && h->slots[right].start_time < h->slots[smallest].start_time)
        smallest = right;

    if (smallest != i) {
        TimeSlot temp = h->slots[i];
        h->slots[i] = h->slots[smallest];
        h->slots[smallest] = temp;
        heapify_down(h, smallest);
    }
}

void heap_insert(MinHeap* h, long long time, int hotel_id) {
    if (h->size >= h->capacity) return;
    h->slots[h->size].start_time = time;
    h->slots[h->size].hotel_id = hotel_id;
    h->slots[h->size].is_booked = 1;
    h->size++;
    heapify_up(h, h->size - 1);
}

TimeSlot heap_extract_min(MinHeap* h) {
    TimeSlot min = h->slots[0];
    h->slots[0] = h->slots[h->size - 1];
    h->size--;
    if (h->size > 0) heapify_down(h, 0);
    return min;
}

long long heap_peek_min_time(MinHeap* h) {
    return (h->size > 0) ? h->slots[0].start_time : -1;
}

int heap_is_empty(MinHeap* h) {
    return h->size == 0;
}

int is_slot_available(MinHeap* h, long long requested_time, int hotel_id) {
    // For simplicity: assume 1-hour slots; check if any booking overlaps
    for (int i = 0; i < h->size; i++) {
        if (h->slots[i].hotel_id == hotel_id) {
            long long booked = h->slots[i].start_time;
            if (llabs(requested_time - booked) < 3600) // 1 hour = 3600 sec
                return 0; // Not available
        }
    }
    return 1; // Available
}

void free_min_heap(MinHeap* h) {
    free(h->slots);
    free(h);
}