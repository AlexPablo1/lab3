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

static struct QueueNode* quick_sort_list(struct QueueNode* head, struct QueueNode** tail) {
    struct QueueNode* slow;
    struct QueueNode* fast;
    struct QueueNode* current;
    struct QueueNode* next;

    struct QueueNode* less_head = NULL;
    struct QueueNode* less_tail = NULL;
    struct QueueNode* equal_head = NULL;
    struct QueueNode* equal_tail = NULL;
    struct QueueNode* greater_head = NULL;
    struct QueueNode* greater_tail = NULL;

    struct QueueNode* sorted_less;
    struct QueueNode* sorted_greater;
    struct QueueNode* result_head;
    struct QueueNode* result_tail;

    int pivot;

    if (head == NULL || head->next == NULL) {
        *tail = head;
        return head;
    }

    slow = head;
    fast = head;

    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }

    pivot = slow->data;

    current = head;

    while (current != NULL) {
        next = current->next;
        current->next = NULL;

        if (current->data < pivot) {
            if (less_head == NULL) {
                less_head = current;
            }
            else {
                less_tail->next = current;
            }
            less_tail = current;
        }
        else if (current->data > pivot) {
            if (greater_head == NULL) {
                greater_head = current;
            }
            else {
                greater_tail->next = current;
            }
            greater_tail = current;
        }
        else {
            if (equal_head == NULL) {
                equal_head = current;
            }
            else {
                equal_tail->next = current;
            }
            equal_tail = current;
        }

        current = next;
    }

    sorted_less = quick_sort_list(less_head, &less_tail);
    sorted_greater = quick_sort_list(greater_head, &greater_tail);

    if (sorted_less != NULL) {
        result_head = sorted_less;
        result_tail = less_tail;
        result_tail->next = equal_head;
        result_tail = equal_tail;
    }
    else {
        result_head = equal_head;
        result_tail = equal_tail;
    }

    if (sorted_greater != NULL) {
        result_tail->next = sorted_greater;
        result_tail = greater_tail;
    }

    *tail = result_tail;

    return result_head;
}

void sort_queue_quick(struct Queue* q) {
    if (q == NULL || q->head == NULL) {
        return;
    }

    q->head = quick_sort_list(q->head, &q->tail);
}