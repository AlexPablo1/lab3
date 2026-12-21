#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <errno.h>
#include <limits.h>
#include "benchmark.h"
#include "queue.h"
#include "sort.h"

#define REPETITIONS 10
#define MIN_VALUE -1000000
#define MAX_VALUE 1000000

static int copy_queue(struct Queue* source, struct Queue* destination) {
    struct QueueNode* current;

    if (source == NULL || destination == NULL) {
        return 0;
    }

    queue_clear(destination);
    current = source->head;

    while (current != NULL) {
        if (!queue_enqueue(destination, current->data)) {
            queue_clear(destination);
            return 0;
        }

        current = current->next;
    }

    return 1;
}

static int read_size(void) {
    char line[128];
    char* endptr;
    long size;

    while (1) {
        printf("\nВведите размер последовательности (0 - выход): ");

        if (fgets(line, sizeof(line), stdin) == NULL) {
            return 0;
        }

        errno = 0;
        size = strtol(line, &endptr, 10);

        if (line == endptr || errno == ERANGE) {
            printf("Некорректный ввод.\n");
            continue;
        }

        while (*endptr == ' ' || *endptr == '\t' ||
            *endptr == '\n' || *endptr == '\r') {
            endptr++;
        }

        if (*endptr != '\0' || size < 0 || size > INT_MAX) {
            printf("Введите неотрицательное целое число.\n");
            continue;
        }

        return (int)size;
    }
}

static int generate_queue(struct Queue* q, int size) {
    short i;
    int value;

    queue_clear(q);

    for (i = 0; i < size; i++) {
        value = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;

        if (!queue_enqueue(q, value)) {
            queue_clear(q);
            return 0;
        }
    }

    return 1;
}

void compare_sorting_performance(void) {
    struct Queue original = { NULL,NULL };
    struct Queue selection_queue = { NULL, NULL };
    struct Queue quick_queue = { NULL, NULL };
    clock_t start;
    clock_t end;
    double selection_time = 0;
    double quick_time = 0;
    int size;
    int i;
    srand((unsigned int)time(NULL));
    while (1) {
        size = read_size();

        if (size == 0) {
            break;
        }

        if (!generate_queue(&original, size)) {
            printf("Ошибка выделения памяти.\n");
            return;
        }

        selection_time = 0;
        quick_time = 0;

        for (i = 0; i < REPETITIONS; i++) {
            if (!copy_queue(&original, &selection_queue) ||
                !copy_queue(&original, &quick_queue)) {
                queue_clear(&original);
                printf("Ошибка выделения памяти.\n");
                return;
            }

            start = clock();
            sort_queue_selection(&selection_queue);
            end = clock();

            selection_time += (double)(end - start) / CLOCKS_PER_SEC;

            start = clock();
            sort_queue_quick(&quick_queue);
            end = clock();

            quick_time += (double)(end - start) / CLOCKS_PER_SEC;

            queue_clear(&selection_queue);
            queue_clear(&quick_queue);
        }

        selection_time = selection_time * 1000 / REPETITIONS;
        quick_time = quick_time * 1000 / REPETITIONS;

        printf("\nКоличество элементов: %d\n", size);
        printf("Selection Sort: %.6f ms\n", selection_time);
        printf("Quick Sort:     %.6f ms\n", quick_time);

        queue_clear(&original);
    }
}