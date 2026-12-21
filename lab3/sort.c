#include <stddef.h>
#include "queue.h"
#include "sort.h"

static int queue_length(struct Queue* q) {
    int count = 0;
    struct QueueNode* cur;

    if (q == NULL) {
        return 0;
    }

    cur = q->head;
    while (cur != NULL) {
        count++;
        cur = cur->next;
    }
    return count;
}

void sort_queue_selection(struct Queue* q) {
    struct Queue sorted = { NULL, NULL };
    int n;
    int i;
    int val;
    int min_val;
    int has_min;
    int removed;

    if (q == NULL || q->head == NULL || q->head->next == NULL) {
        return;
    }

    n = queue_length(q);

    while (n > 0) {
        has_min = 0;
        min_val = 0;

        for (i = 0; i < n; i++) {
            if (!queue_dequeue(q, &val)) {
                queue_clear(&sorted);
                queue_clear(q);
                return;
            }
            if (!has_min || val < min_val) {
                min_val = val;
                has_min = 1;
            }
            if (!queue_enqueue(q, val)) {
                queue_clear(&sorted);
                queue_clear(q);
                return;
            }
        }

        removed = 0;
        for (i = 0; i < n; i++) {
            if (!queue_dequeue(q, &val)) {
                queue_clear(&sorted);
                queue_clear(q);
                return;
            }
            if (!removed && val == min_val) {
                removed = 1;
            }
            else {
                if (!queue_enqueue(q, val)) {
                    queue_clear(&sorted);
                    queue_clear(q);
                    return;
                }
            }
        }

        if (!queue_enqueue(&sorted, min_val)) {
            queue_clear(&sorted);
            queue_clear(q);
            return;
        }
        n--;
    }

    while (queue_dequeue(&sorted, &val)) {
        if (!queue_enqueue(q, val)) {
            queue_clear(&sorted);
            queue_clear(q);
            return;
        }
    }
}



static int queue_drain_into(struct Queue* dst, struct Queue* src) {
    int val;

    while (queue_dequeue(src, &val)) {
        if (!queue_enqueue(dst, val)) {
            queue_clear(src);
            return 0;
        }
    }
    return 1;
}

void sort_queue_quick(struct Queue* q) {
    struct Queue less = { NULL, NULL };
    struct Queue greater = { NULL, NULL };
    int pivot;
    int val;

    if (q == NULL || q->head == NULL || q->head->next == NULL) {
        return;
    }

    if (!queue_dequeue(q, &pivot)) {
        return;
    }

    while (queue_dequeue(q, &val)) {
        if (val < pivot) {
            if (!queue_enqueue(&less, val)) {
                queue_clear(&less);
                queue_clear(&greater);
                queue_clear(q);
                return;
            }
        }
        else {
            if (!queue_enqueue(&greater, val)) {
                queue_clear(&less);
                queue_clear(&greater);
                queue_clear(q);
                return;
            }
        }
    }

    sort_queue_quick(&less);
    sort_queue_quick(&greater);

    if (!queue_drain_into(q, &less)) {
        queue_clear(&greater);
        queue_clear(q);
        return;
    }

    if (!queue_enqueue(q, pivot)) {
        queue_clear(&greater);
        queue_clear(q);
        return;
    }

    if (!queue_drain_into(q, &greater)) {
        queue_clear(q);
        return;
    }
}