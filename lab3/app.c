#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <errno.h>
#include <ctype.h>
#include <stdlib.h>
#include <ctype.h>
#include "sort.h"
#include "io.h"
#include "app.h"
#include "queue.h"
#include "benchmark.h"
static int read_sort_choice(void) {
    char line[128];
    char extra[128];
    char* endptr;
    long choice;
    size_t len;

    while (1) {
        printf("\nВыберите сортировку:\n");
        printf("1. Сортировка выбором\n");
        printf("2. Быстрая сортировка\n");
        printf("Ваш выбор: ");

        if (fgets(line, sizeof(line), stdin) == NULL) {
            return 0;
        }

        len = strlen(line);

        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }
        else if (!feof(stdin)) {
            while (fgets(extra, sizeof(extra), stdin) != NULL) {
                if (strchr(extra, '\n') != NULL) {
                    break;
                }
            }

            printf("Ошибка: слишком длинный ввод.\n");
            continue;
        }

        errno = 0;
        choice = strtol(line, &endptr, 10);

        if (line == endptr || errno == ERANGE) {
            printf("Ошибка: введите 1 или 2.\n");
            continue;
        }

        while (isspace((unsigned char)*endptr)) {
            endptr++;
        }

        if (*endptr == '\0' && (choice == 1 || choice == 2)) {
            return (int)choice;
        }

        printf("Ошибка: введите только 1 или 2.\n");
    }
}

int run_app(int argc, char* argv[]) {
    int keep_going;
    int sort_choice;
    struct Queue q;
    FILE* fp;

    setlocale(LC_ALL, "");
    printf("argc = %d\n", argc);

    for (int i = 0; i < argc; i++) {
        printf("argv[%d] = [%s]\n", i, argv[i]);
    }

    if (argc == 2 && strcmp(argv[1], "-compare") == 0) {
        compare_sorting_performance();
        return 0;
    }
    if (argc == 1) {
        keep_going = 1;

        while (keep_going) {
            queue_init(&q);

            if (!read_series_into_queue(&q)) {
                queue_clear(&q);
                return 1;
            }

            sort_choice = read_sort_choice();

            if (sort_choice == 0) {
                queue_clear(&q);
                return 1;
            }

            fp = fopen("output.txt", "a");

            if (fp == NULL) {
                printf("Ошибка открытия файла output.txt.\n");
                queue_clear(&q);
                return 1;
            }

            if (!append_queue_line(fp, &q, "SRC:")) {
                printf("Ошибка записи исходного ряда.\n");
                fclose(fp);
                queue_clear(&q);
                return 1;
            }

            switch (sort_choice) {
            case 1:
                sort_queue_selection(&q);
                break;
            case 2:
                sort_queue_hoare(&q);
                break;
            }

            if (!append_queue_line(fp, &q, "SORTED:")) {
                printf("Ошибка записи отсортированного ряда.\n");
                fclose(fp);
                queue_clear(&q);
                return 1;
            }

            fprintf(fp, "---\n");
            fclose(fp);

            queue_clear(&q);

            printf("Исходный и отсортированный ряды записаны в output.txt.\n");

            keep_going = ask_repeat_until_zero();
        }

        return 0;
    }

    if (argc == 3 && strcmp(argv[1], "-file") == 0) {
        if (!print_last_pair_from_file(argv[2])) {
            return 1;
        }

        return 0;
    }

    printf("Неверные аргументы. Используйте: %s или %s -file <имя_файла>\n", argv[0], argv[0]);

    return 1;
}