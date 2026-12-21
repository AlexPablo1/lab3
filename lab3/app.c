#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <stdlib.h>
#include "sort.h"
#include "io.h"
#include "app.h"
#include "queue.h"
#include "benchmark.h"

int read_sort_choice(void)
{
    int choice = 0;
    int status = 0;

    while (1) {
        printf("\nВыберите сортировку:\n");
        printf("1. Сортировка выбором\n");
        printf("2. Быстрая сортировка\n");
        printf("Ваш выбор: ");

        status = read_integer_line(&choice);

        if (status == -1) {
            return 0;
        }

        if (status == 1 && (choice == 1 || choice == 2)) {
            return choice;
        }

        printf("Ошибка: введите только 1 или 2.\n");
    }
}

int run_app(int argc, char* argv[])
{
    short keep_going = 1;
    int sort_choice = 0;
    struct Queue q = { NULL, NULL };
    FILE* fp = NULL;
    int result = 0;

    setlocale(LC_ALL, "");

    if (argc == 2 && strcmp(argv[1], "--compare") == 0) {
        compare_sorting_performance();
        return 0;
    }

    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        if (!print_last_pair_from_file(argv[2])) {
            return 1;
        }

        return 0;
    }

    if (argc != 1) {
        printf("Неверные аргументы. Используйте: %s или %s --file <имя_файла>\n", argv[0], argv[0]);
        return 1;
    }

    while (keep_going) {
        while (queue_pop(&q, NULL)) {
        }

        if (!read_series_into_queue(&q)) {
            result = 1;
        }
        else {
            sort_choice = read_sort_choice();

            if (sort_choice == 0) {
                result = 1;
            }
            else {
                fp = fopen("output.txt", "a");

                if (fp == NULL) {
                    printf("Ошибка открытия файла output.txt.\n");
                    result = 1;
                }
                else {
                    if (!append_queue_line(fp, &q, "SRC:")) {
                        printf("Ошибка записи исходного ряда.\n");
                        result = 1;
                    }
                    else {
                        if (sort_choice == 1) {
                            if (!sort_queue_selection(&q)) {
                                printf("Ошибка сортировки выбором.\n");
                                result = 1;
                            }
                        }
                        else {
                            if (!sort_queue_quick(&q)) {
                                printf("Ошибка быстрой сортировки.\n");
                                result = 1;
                            }
                        }

                        if (result == 0) {
                            if (!append_queue_line(fp, &q, "SORTED:")) {
                                printf("Ошибка записи отсортированного ряда.\n");
                                result = 1;
                            }
                            else {
                                fprintf(fp, "---\n");
                                printf("Исходный и отсортированный ряды записаны в output.txt.\n");
                            }
                        }
                    }

                    fclose(fp);
                }
            }
        }

        while (queue_pop(&q, NULL)) {
        }

        if (result != 0) {
            return result;
        }

        keep_going = ask_repeat_until_zero();
    }

    return 0;
}