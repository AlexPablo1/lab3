#include <stdlib.h>
#include "queue.h"

void queue_init(struct Queue* q) {
    if (q == NULL) {
        return;
    }
    q->head = NULL;
    q->tail = NULL;
}

int queue_enqueue(struct Queue* q, int value) {
    struct QueueNode* node;

    if (q == NULL) {
        return 0;
    }

    node = (struct QueueNode*)malloc(sizeof(struct QueueNode));
    if (node == NULL) {
        return 0;
    }

    node->data = value;
    node->next = NULL;

    if (q->head == NULL) {
        q->head = node;
        q->tail = node;
    }
    else {
        q->tail->next = node;
        q->tail = node;
    }

    return 1;
}

int queue_dequeue(struct Queue* q, int* out_value) {
    struct QueueNode* temp;

    if (q == NULL || q->head == NULL) {
        return 0;
    }

    temp = q->head;
    if (out_value != NULL) {
        *out_value = temp->data;
    }
    q->head = temp->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }

    free(temp);
    return 1;
}

void queue_clear(struct Queue* q) {
    int dummy;

    if (q == NULL) {
        return;
    }

    while (queue_dequeue(q, &dummy)) {
    }
}