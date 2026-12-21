#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include <limits.h>
#include "io.h"
#include "queue.h"

void skip_rest_of_line(FILE* fp, int ch)
{
    while (!feof(fp) && ch != '\n') {
        ch = fgetc(fp);
    }
}

int scan_int(FILE* fp, int* ch, int* value)
{
    long long acc = 0;
    long long limit = INT_MAX;
    int negative = 0;
    int digits = 0;
    int overflow = 0;

    if (*ch == '-' || *ch == '+') {
        negative = (*ch == '-');

        if (negative) {
            limit = -(long long)INT_MIN;
        }

        *ch = fgetc(fp);
    }

    while (!feof(fp) && *ch >= '0' && *ch <= '9') {
        int digit = *ch - '0';
        digits++;

        if (!overflow) {
            if (acc > (limit - digit) / 10) {
                overflow = 1;
            }
            else {
                acc = acc * 10 + digit;
            }
        }

        *ch = fgetc(fp);
    }

    if (digits == 0 || overflow) {
        return 0;
    }

    *value = (int)(negative ? -acc : acc);

    return 1;
}

int read_integer_line(int* value)
{
    int ch = 0;
    int ok = 0;

    ch = fgetc(stdin);

    if (feof(stdin)) {
        return -1;
    }

    while (!feof(stdin) && ch != '\n' && isspace((unsigned char)ch)) {
        ch = fgetc(stdin);
    }

    ok = scan_int(stdin, &ch, value) &&
        (feof(stdin) || isspace((unsigned char)ch));

    if (ok) {
        while (!feof(stdin) && ch != '\n') {
            if (!isspace((unsigned char)ch)) {
                ok = 0;
            }

            ch = fgetc(stdin);
        }
    }
    else {
        skip_rest_of_line(stdin, ch);
    }

    return ok;
}

int read_series_line(FILE* fp, struct Queue* q)
{
    int ch = 0;
    int value = 0;
    int count = 0;

    ch = fgetc(fp);

    if (feof(fp)) {
        return -2;
    }

    while (!feof(fp) && ch != '\n') {
        while (!feof(fp) && ch != '\n' && isspace((unsigned char)ch)) {
            ch = fgetc(fp);
        }

        if (!feof(fp) && ch != '\n') {
            if (!scan_int(fp, &ch, &value) ||
                (!feof(fp) && !isspace((unsigned char)ch))) {
                skip_rest_of_line(fp, ch);
                return 0;
            }

            if (!queue_push(q, value)) {
                return -1;
            }

            count++;
        }
    }

    return count > 0;
}

void print_line_from(FILE* fp, long pos, int skip)
{
    int ch = 0;

    fseek(fp, pos, SEEK_SET);

    while (skip > 0 && !feof(fp)) {
        fgetc(fp);
        skip--;
    }

    ch = fgetc(fp);

    while (!feof(fp) && ch != '\n') {
        putchar(ch);
        ch = fgetc(fp);
    }

    putchar('\n');
}

int match_tail(FILE* fp, int* ch, char* text)
{
    int i = 0;

    while (text[i] != '\0') {
        *ch = fgetc(fp);

        if (feof(fp) || *ch != (unsigned char)text[i]) {
            return 0;
        }

        i++;
    }

    return 1;
}

int print_last_pair_from_file(char* filename)
{
    FILE* fp;
    long line_start = 0;
    long orig_pos = -1;
    long sorted_pos = -1;
    int ch = 0;
    int kind = 0;

    if (filename == NULL) {
        return 0;
    }

    fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Не удалось открыть файл %s.\n", filename);
        return 0;
    }

    line_start = ftell(fp);
    ch = fgetc(fp);

    while (!feof(fp)) {
        kind = 0;

        if (ch == 'S') {
            ch = fgetc(fp);

            if (!feof(fp) && ch == 'R' && match_tail(fp, &ch, "C:")) {
                kind = 1;
            }
            else if (!feof(fp) && ch == 'O' && match_tail(fp, &ch, "RTED:")) {
                kind = 2;
            }
        }

        if (kind == 1) {
            orig_pos = line_start;
            sorted_pos = -1;
        }
        else if (kind == 2 && orig_pos >= 0) {
            sorted_pos = line_start;
        }

        skip_rest_of_line(fp, ch);

        line_start = ftell(fp);
        ch = fgetc(fp);
    }

    if (orig_pos < 0) {
        fclose(fp);
        printf("В файле нет записей рядов.\n");
        return 1;
    }

    printf("Исходный:");
    print_line_from(fp, orig_pos, 4);

    if (sorted_pos >= 0) {
        printf("Отсортированный:");
        print_line_from(fp, sorted_pos, 7);
    }

    fclose(fp);

    return 1;
}

int read_series_into_queue(struct Queue* q)
{
    int result = 0;

    if (q == NULL) {
        return 0;
    }

    while (1) {
        printf("Введите последовательность целых чисел через пробел:\n");

        result = read_series_line(stdin, q);

        if (result == 1) {
            return 1;
        }

        while (queue_pop(q, NULL)) {
        }

        if (result == -2) {
            printf("Ошибка чтения ввода.\n");
            return 0;
        }

        if (result == -1) {
            printf("Ошибка выделения памяти.\n");
            return 0;
        }

        printf("Ошибка: введите только целые числа через пробел. Повторите ввод.\n");
    }
}

int append_queue_line(FILE* fp, struct Queue* q, char* tag)
{
    struct Queue temp = { NULL, NULL };
    int value = 0;
    int first = 1;
    int result = 1;

    if (fp == NULL || q == NULL || tag == NULL) {
        return 0;
    }

    if (!queue_copy(&temp, q)) {
        return 0;
    }

    fprintf(fp, "%s ", tag);

    while (queue_pop(&temp, &value)) {
        if (!first) {
            fprintf(fp, " ");
        }

        fprintf(fp, "%d", value);
        first = 0;
    }

    fprintf(fp, "\n");

    if (ferror(fp)) {
        result = 0;
    }

    return result;
}

int ask_repeat_until_zero(void)
{
    int choice = 0;
    int status = 0;

    while (1) {
        printf("Записать ещё один ряд? (1 - да, 0 - выход): ");

        status = read_integer_line(&choice);

        if (status == -1) {
            return 0;
        }

        if (status == 1) {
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


