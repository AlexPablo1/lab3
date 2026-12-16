#include <stddef.h>
#include "queue.h"
#include "sort.h"

void sort_queue_selection(struct Queue* q) {
    struct QueueNode* outer;
    struct QueueNode* inner;
    struct QueueNode* min_node;
    int tmp;

    if (q == NULL || q->head == NULL) {
        return;
    }

    outer = q->head;
    while (outer->next != NULL) {
        min_node = outer;
        inner = outer->next;

        while (inner != NULL) {
            if (inner->data < min_node->data) {
                min_node = inner;
            }
            inner = inner->next;
        }

        if (min_node != outer) {
            tmp = outer->data;
            outer->data = min_node->data;
            min_node->data = tmp;
        }

        outer = outer->next;
    }
}