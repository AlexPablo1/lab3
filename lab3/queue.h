#pragma once
struct QueueNode {
    int data;
    struct QueueNode* next;
};

struct Queue {
    struct QueueNode* head;
    struct QueueNode* tail;
};
void queue_init(struct Queue* q);
int queue_enqueue(struct Queue* q, int value);
int queue_dequeue(struct Queue* q, int* out_value);
void queue_clear(struct Queue* q);