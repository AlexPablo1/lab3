#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>
#include "benchmark.h"
#include "io.h"
#include "queue.h"
#include "sort.h"

#define REPETITIONS 100
#define MIN_VALUE -1000000
#define MAX_VALUE 1000000

int read_size(void)
{
    int size = 0;
    int status = 0;

    while (1) {
        printf("\nВведите размер последовательности (0 - выход): ");

        status = read_integer_line(&size);

        if (status == -1) {
            return 0;
        }

        if (status == 1 && size >= 0) {
            return size;
        }

        printf("Введите неотрицательное целое число.\n");
    }
}

int generate_queue(struct Queue* q, int size)
{
    int i = 0;
    int value = 0;

    while (queue_pop(q, NULL)) {
    }

    for (i = 0; i < size; i++) {
        value = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;

        if (!queue_push(q, value)) {
            while (queue_pop(q, NULL)) {
            }
            return 0;
        }
    }

    return 1;
}

void compare_sorting_performance(void)
{
    struct Queue original = { NULL, NULL };
    struct Queue selection_queue = { NULL, NULL };
    struct Queue quick_queue = { NULL, NULL };
    LARGE_INTEGER start = { 0 };
    LARGE_INTEGER end = { 0 };
    LARGE_INTEGER frequency = { 0 };
    double selection_time = 0;
    double quick_time = 0;
    int size = 0;
    int i = 0;

    srand((unsigned int)time(NULL));

    if (!QueryPerformanceFrequency(&frequency)) {
        printf("Не удалось получить частоту таймера.\n");
        return;
    }

    while (1) {
        size = read_size();

        if (size == 0) {
            return;
        }

        if (!generate_queue(&original, size)) {
            printf("Ошибка выделения памяти.\n");
            return;
        }

        selection_time = 0;
        quick_time = 0;

        for (i = 0; i < REPETITIONS; i++) {
            if (!queue_copy(&selection_queue, &original) ||
                !queue_copy(&quick_queue, &original)) {
                printf("Ошибка выделения памяти.\n");
                return;
            }

            QueryPerformanceCounter(&start);

            if (!sort_queue_selection(&selection_queue)) {
                printf("Ошибка сортировки выбором.\n");
                return;
            }

            QueryPerformanceCounter(&end);

            selection_time +=
                (double)(end.QuadPart - start.QuadPart) * 1000.0 /
                frequency.QuadPart;

            QueryPerformanceCounter(&start);

            if (!sort_queue_quick(&quick_queue)) {
                printf("Ошибка быстрой сортировки.\n");
                return;
            }

            QueryPerformanceCounter(&end);

            quick_time +=
                (double)(end.QuadPart - start.QuadPart) * 1000.0 /
                frequency.QuadPart;

            while (queue_pop(&selection_queue, NULL)) {
            }

            while (queue_pop(&quick_queue, NULL)) {
            }
        }

        selection_time /= REPETITIONS;
        quick_time /= REPETITIONS;

        printf("\nКоличество элементов: %d\n", size);
        printf("Selection Sort: %.6f ms\n", selection_time);
        printf("Quick Sort:     %.6f ms\n", quick_time);

        while (queue_pop(&original, NULL)) {
        }
    }
}