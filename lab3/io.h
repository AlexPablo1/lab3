#pragma once
#include <stdio.h>
#include "queue.h"
int read_series_into_queue(struct Queue* q);
int append_queue_line(FILE* fp, struct Queue* q, char* tag);
int ask_repeat_until_zero(void);
int read_integer_line(int* value);
int print_last_pair_from_file(char* filename);