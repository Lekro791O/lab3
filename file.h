#ifndef FILE_H
#define FILE_H
#include "deque.h"
int write_deque(const char *filename, const Deque *deque);
Deque *read_deque(const char *filename);
int write_array(const char *filename, const int *array, int size);
int *read_array(const char *filename, int *size);
char *read_stdin_line(void);
#endif