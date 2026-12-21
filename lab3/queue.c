#include <stdlib.h>
#include "queue.h"

int queue_push(Queue* q, int value)
{
    QueueNode* node;

    if (q == NULL) {
        return 0;
    }

    node = malloc(sizeof(QueueNode));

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

int queue_pop(Queue* q, int* value)
{
    QueueNode* node;

    if (q == NULL || q->head == NULL) {
        return 0;
    }

    node = q->head;

    if (value != NULL) {
        *value = node->data;
    }

    q->head = node->next;

    if (q->head == NULL) {
        q->tail = NULL;
    }

    free(node);

    return 1;
}

int queue_copy(Queue* dst, Queue* src)
{
    Queue temp = { NULL, NULL };
    QueueNode* current;

    if (dst == NULL || src == NULL) {
        return 0;
    }

    if (dst == src) {
        return 1;
    }

    current = src->head;

    while (current != NULL) {
        if (!queue_push(&temp, current->data)) {
            while (queue_pop(&temp, NULL)) {
            }
            return 0;
        }

        current = current->next;
    }

    while (queue_pop(dst, NULL)) {
    }

    dst->head = temp.head;
    dst->tail = temp.tail;

    return 1;
}