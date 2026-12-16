#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "queue.h"
#include "io.h"

int read_series_into_queue(struct Queue* q) {
    char line[4096];
    char* ptr;
    char* endptr;
    long val;

    if (q == NULL) {
        return 0;
    }

    printf("Введите последовательность чисел через пробел и нажмите Enter:\n");
    if (fgets(line, sizeof(line), stdin) == NULL) {
        printf("Ошибка чтения ввода.\n");
        return 0;
    }

    ptr = line;
    errno = 0;
    val = strtol(ptr, &endptr, 10);

    while (ptr != endptr) {
        if (errno == ERANGE) {
            printf("Ошибка: число выходит за допустимый диапазон.\n");
            return 0;
        }
        if (!queue_enqueue(q, (int)val)) {
            printf("Ошибка выделения памяти.\n");
            return 0;
        }
        ptr = endptr;
        errno = 0;
        val = strtol(ptr, &endptr, 10);
    }

    return 1;
}

int append_queue_line(FILE* fp, struct Queue* q, char* tag) {
    struct QueueNode* current;
    int first = 1;

    if (fp == NULL || q == NULL || tag == NULL) {
        return 0;
    }

    fprintf(fp, "%s ", tag);
    current = q->head;
    while (current != NULL) {
        if (!first) {
            fprintf(fp, " ");
        }
        fprintf(fp, "%d", current->data);
        first = 0;
        current = current->next;
    }
    fprintf(fp, "\n");
    return 1;
}

int ask_repeat_until_zero(void) {
    char line[128];
    char* ptr;
    char* endptr;
    long choice;

    while (1) {
        printf("Записать ещё один ряд? (1 - да, 0 - выход): ");
        if (fgets(line, sizeof(line), stdin) == NULL) {
            return 0;
        }

        ptr = line;
        errno = 0;
        choice = strtol(ptr, &endptr, 10);

        if (ptr != endptr && errno != ERANGE) {
            if (choice == 0) {
                return 0;
            }
            if (choice == 1) {
                return 1;
            }
        }
        printf("Введите 1 для продолжения или 0 для выхода.\n");
    }
}

int print_last_pair_from_file(char* filename) {
    FILE* fp;
    char line[4096];
    char last_orig[4096];
    char last_sorted[4096];
    int has_orig = 0;
    int has_sorted = 0;

    if (filename == NULL) {
        return 0;
    }

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Не удалось открыть файл %s.\n", filename);
        return 0;
    }

    last_orig[0] = '\0';
    last_sorted[0] = '\0';

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strncmp(line, "SRC:", 4) == 0) {
            strcpy(last_orig, line + 4);
            has_orig = 1;
            has_sorted = 0;
            last_sorted[0] = '\0';
        }
        else if (strncmp(line, "SORTED:", 7) == 0) {
            strcpy(last_sorted, line + 7);
            has_sorted = 1;
        }
    }

    fclose(fp);

    if (!has_orig && !has_sorted) {
        printf("В файле нет записей рядов.\n");
        return 1;
    }

    if (has_orig) {
        printf("Исходный:%s", last_orig);
    }
    if (has_sorted) {
        printf("Отсортированный:%s", last_sorted);
    }

    return 1;
}