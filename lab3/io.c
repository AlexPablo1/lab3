#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "queue.h"
#include "io.h"

static int read_line(char* line, size_t size) {
    size_t len;
    char extra[128];

    if (fgets(line, (int)size, stdin) == NULL) {
        return 0;
    }

    len = strlen(line);

    if (len > 0 && line[len - 1] == '\n') {
        line[len - 1] = '\0';
        return 1;
    }

    if (!feof(stdin)) {
        while (fgets(extra, sizeof(extra), stdin) != NULL) {
            if (strchr(extra, '\n') != NULL) {
                break;
            }
        }

        return -1;
    }

    return 1;
}

static int parse_integer(const char* line, int* result) {
    char* endptr;
    long value;

    if (line == NULL || result == NULL) {
        return 0;
    }

    errno = 0;
    value = strtol(line, &endptr, 10);

    if (line == endptr || errno == ERANGE ||
        value < INT_MIN || value > INT_MAX) {
        return 0;
    }

    while (isspace((unsigned char)*endptr)) {
        endptr++;
    }

    if (*endptr != '\0') {
        return 0;
    }

    *result = (int)value;
    return 1;
}

static int parse_series(const char* line, struct Queue* q) {
    const char* ptr;
    char* endptr;
    long value;
    int count = 0;

    ptr = line;

    while (isspace((unsigned char)*ptr)) {
        ptr++;
    }

    if (*ptr == '\0') {
        return 0;
    }

    while (*ptr != '\0') {
        errno = 0;
        value = strtol(ptr, &endptr, 10);

        if (ptr == endptr || errno == ERANGE ||
            value < INT_MIN || value > INT_MAX) {
            return 0;
        }

        if (*endptr != '\0' &&
            !isspace((unsigned char)*endptr)) {
            return 0;
        }

        if (!queue_enqueue(q, (int)value)) {
            return -1;
        }

        count++;
        ptr = endptr;

        while (isspace((unsigned char)*ptr)) {
            ptr++;
        }
    }

    return count > 0;
}

int read_series_into_queue(struct Queue* q) {
    char line[4096];
    int result;

    if (q == NULL) {
        return 0;
    }

    while (1) {
        printf("Введите последовательность целых чисел через пробел:\n");

        result = read_line(line, sizeof(line));

        if (result == 0) {
            printf("Ошибка чтения ввода.\n");
            return 0;
        }

        if (result == -1) {
            printf("Ошибка: слишком длинная строка.\n");
            continue;
        }

        result = parse_series(line, q);

        if (result == 1) {
            return 1;
        }

        queue_clear(q);

        if (result == -1) {
            printf("Ошибка выделения памяти.\n");
            return 0;
        }

        printf("Ошибка: введите только целые числа через пробел. Повторите ввод.\n");
    }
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
    return !ferror(fp);
}

int ask_repeat_until_zero(void) {
    char line[128];
    int choice;
    int result;

    while (1) {
        printf("Записать ещё один ряд? (1 - да, 0 - выход): ");

        result = read_line(line, sizeof(line));

        if (result == 0) {
            return 0;
        }

        if (result == -1) {
            printf("Ошибка: слишком длинный ввод.\n");
            continue;
        }

        if (parse_integer(line, &choice)) {
            if (choice == 0) {
                return 0;
            }

            if (choice == 1) {
                return 1;
            }
        }

        printf("Ошибка: введите только 1 или 0.\n");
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
        else if (strncmp(line, "SORTED:", 7) == 0 && has_orig) {
            strcpy(last_sorted, line + 7);
            has_sorted = 1;
        }
    }

    fclose(fp);

    if (!has_orig) {
        printf("В файле нет записей рядов.\n");
        return 1;
    }

    printf("Исходный:%s", last_orig);

    if (has_sorted) {
        printf("Отсортированный:%s", last_sorted);
    }

    return 1;
}