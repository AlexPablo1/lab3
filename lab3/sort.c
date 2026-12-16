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

static struct QueueNode* get_node(struct QueueNode* head, int index) {
    int i = 0;

    while (i < index && head != NULL) {
        head = head->next;
        i++;
    }

    return head;
}

static int partition(struct QueueNode* head, int left, int right) {
    int i = left - 1;
    int j = right + 1;
    int pivot = get_node(head, (left + right) / 2)->data;
    int tmp;

    while (1) {
        i++;

        while (get_node(head, i)->data < pivot) {
            i++;
        }

        j--;

        while (get_node(head, j)->data > pivot) {
            j--;
        }

        if (i >= j) {
            return j;
        }

        struct QueueNode* node_i = get_node(head, i);
        struct QueueNode* node_j = get_node(head, j);

        tmp = node_i->data;
        node_i->data = node_j->data;
        node_j->data = tmp;
    }
}

static void quick_sort(struct QueueNode* head, int left, int right) {
    if (left >= right) {
        return;
    }
    int p = partition(head, left, right);
    quick_sort(head, left, p);
    quick_sort(head, p + 1, right);
}

void sort_queue_hoare(struct Queue* q) {
    if (q == NULL || q->head == NULL) {
        return;
    }

    int size = 0;
    struct QueueNode* current = q->head;

    while (current != NULL) {
        size++;
        current = current->next;
    }

    quick_sort(q->head, 0, size - 1);
}