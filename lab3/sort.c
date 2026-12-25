#include <stddef.h>
#include "queue.h"
#include "sort.h"

void clear_temp_queue(Queue* q)
{
    while (queue_pop(q, NULL)) {
    }
}




int sort_queue_selection(Queue* q)
{
    Queue tmp = { NULL, NULL };
    int n = 0;
    int i = 0;
    int val = 0;
    int min_val = 0;
    if (q == NULL) {
        return 0;
    }
    while (queue_pop(q, &val)) {
        if (!queue_push(&tmp, val)) {
            clear_temp_queue(&tmp);
            return 0;
        }
        n++;
    }
    while (n > 0) {
        if (!queue_pop(&tmp, &min_val)) {
            clear_temp_queue(&tmp);
            return 0;
        }
        for (i = 1; i < n; i++) {
            if (!queue_pop(&tmp, &val)) {
                clear_temp_queue(&tmp);
                return 0;
            }
            if (val < min_val) {
                if (!queue_push(&tmp, min_val)) {
                    clear_temp_queue(&tmp);
                    return 0;
                }
                min_val = val;
            }
            else {
                if (!queue_push(&tmp, val)) {
                    clear_temp_queue(&tmp);
                    return 0;
                }
            }
        }

        if (!queue_push(q, min_val)) {
            clear_temp_queue(&tmp);
            return 0;
        }
        n--;
    }
    return 1;
}

int median_of_three(int a, int b, int c)
{
    if ((a >= b && a <= c) || (a <= b && a >= c)) {
        return a;
    }
    if ((b >= a && b <= c) || (b <= a && b >= c)) {
        return b;
    }
    return c;
}

int quick_sort(Queue* q, int n)
{
    Queue greater = { NULL, NULL };
    int first = 0;
    int middle = 0;
    int last = 0;
    int pivot = 0;
    int val = 0;
    int i = 0;
    int less_count = 0;
    int greater_count = 0;
    int eq_count = 0;

    if (n <= 1) {
        return 1;
    }
    for (i = 0; i < n; i++) {
        if (!queue_pop(q, &val)) {
            return 0;
        }

        if (i == 0) {
            first = val;
        }

        if (i == n / 2) {
            middle = val;
        }

        if (i == n - 1) {
            last = val;
        }

        if (!queue_push(q, val)) {
            return 0;
        }
    }

    pivot = median_of_three(first, middle, last);

    for (i = 0; i < n; i++) {
        if (!queue_pop(q, &val)) {
            clear_temp_queue(&greater);
            return 0;
        }

        if (val < pivot) {
            if (!queue_push(q, val)) {
                clear_temp_queue(&greater);
                return 0;
            }
            less_count++;
        }
        else if (val > pivot) {
            if (!queue_push(&greater, val)) {
                clear_temp_queue(&greater);
                return 0;
            }
            greater_count++;
        }
        else {
            eq_count++;
        }
    }

    if (!quick_sort(q, less_count)) {
        clear_temp_queue(&greater);
        return 0;
    }

    if (!quick_sort(&greater, greater_count)) {
        clear_temp_queue(&greater);
        return 0;
    }

    for (i = 0; i < eq_count; i++) {
        if (!queue_push(q, pivot)) {
            clear_temp_queue(&greater);
            return 0;
        }
    }

    while (queue_pop(&greater, &val)) {
        if (!queue_push(q, val)) {
            clear_temp_queue(&greater);
            return 0;
        }
    }

    return 1;
}

int sort_queue_quick(Queue* q)
{
    Queue tmp = { NULL, NULL };
    int n = 0;
    int val = 0;

    if (q == NULL) {
        return 0;
    }

    while (queue_pop(q, &val)) {
        if (!queue_push(&tmp, val)) {
            clear_temp_queue(&tmp);
            return 0;
        }
        n++;
    }

    while (queue_pop(&tmp, &val)) {
        if (!queue_push(q, val)) {
            clear_temp_queue(&tmp);
            return 0;
        }
    }

    return quick_sort(q, n);
}