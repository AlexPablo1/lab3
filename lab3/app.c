#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>
#include "queue.h"
#include "sort.h"
#include "io.h"
#include "app.h"

int run_app(int argc, char* argv[]) {
    int keep_going;
    struct Queue q;
    FILE* fp;

    setlocale(LC_ALL, "");

    if (argc == 1) {
        keep_going = 1;
        while (keep_going) {
            queue_init(&q);

            if (!read_series_into_queue(&q)) {
                queue_clear(&q);
                return 1;
            }

            fp = fopen("output.txt", "a");
            if (fp == NULL) {
                printf("Ошибка открытия файла output.txt.\n");
                queue_clear(&q);
                return 1;
            }

            append_queue_line(fp, &q, "SRC:");
            sort_queue_selection(&q);
            append_queue_line(fp, &q, "SORTED:");
            fprintf(fp, "---\n");
            fclose(fp);

            queue_clear(&q);
            printf("Ряды дописаны в output.txt.\n");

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