// heap.h
#ifndef HEAP_H
#define HEAP_H

typedef struct TimeSlot {
    long long start_time; // Unix timestamp
    int hotel_id;
    int is_booked;
} TimeSlot;

typedef struct {
    TimeSlot* slots;
    int capacity;
    int size;
} MinHeap;

MinHeap* create_min_heap(int capacity);
void heap_insert(MinHeap* h, long long time, int hotel_id);
TimeSlot heap_extract_min(MinHeap* h);
long long heap_peek_min_time(MinHeap* h);
int heap_is_empty(MinHeap* h);
void free_min_heap(MinHeap* h);

// Utility: check if a time slot is available for a hotel
int is_slot_available(MinHeap* h, long long requested_time, int hotel_id);

#endif // HEAP_H