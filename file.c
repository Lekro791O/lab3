#include <stdio.h>
#include <stdlib.h>
#include "file.h"
#include "deque.h"
#include <stdint.h>
#include <limits.h>
#include <errno.h>

static int read_number(FILE *file, int *value)
{
    char text[128];
    char *end;
    int result = fscanf(file, "%127s", text);

    if (result != 1)
        return ferror(file) ? -1 : 0;

    errno = 0;
    long number = strtol(text, &end, 10);
    if (end == text || *end != '\0' || end - text == 127 ||
        errno == ERANGE || number < INT_MIN || number > INT_MAX)
        return -1;

    *value = (int)number;
    return 1;
}

int write_deque(const char *filename, const Deque *deque)
{
    if (filename == NULL || deque == NULL)
    {
        return 0;
    }
    FILE *file = fopen(filename, "w");
    if (file == NULL)
    {
        return 0;
    }
    Node *current = deque->head;
    while (current != NULL)
    {
        if (fprintf(file, "%d ", current->data) < 0)
        {
            fclose(file);
            return 0;
        }
        current = current->next;
    }
    if (fputc('\n', file) == EOF)
    {
        fclose(file);
        return 0;
    }
    if (fclose(file) != 0)
    {
        return 0;
    }
    return 1;
}
Deque *read_deque(const char *filename)
{
    if (filename == NULL)
    {
        return NULL;
    }

    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        return NULL;
    }

    Deque *deque = create_deque();

    if (deque == NULL)
    {
        fclose(file);
        return NULL;
    }
    int value;
    int result;
    while ((result = read_number(file, &value)) == 1)
    {
        if (!push_back(deque, value))
        {
            free_deque(deque);
            fclose(file);
            return NULL;
        }
    }

    if (result < 0)
    {
        free_deque(deque);
        fclose(file);
        return NULL;
    }

    fclose(file);
    return deque;
}
int write_array(const char *filename, const int *array, int size)
{
    if (filename == NULL || (array == NULL && size > 0) || size < 0)
    {
        return 0;
    }
    FILE *file = fopen(filename, "w");
    if (file == NULL)
    {
        return 0;
    }
    for (int i = 0; i < size; i++)
    {
        if (fprintf(file, "%d ", array[i]) < 0)
        {
            fclose(file);
            return 0;
        }
    }
    if (fclose(file) != 0)
    {
        return 0;
    }
    return 1;
}
int *read_array(const char *filename, int *size)
{
    if (filename == NULL || size == NULL)
    {
        return NULL;
    }
    *size = 0;
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        return NULL;
    }
    int capacity = 8;
    int count = 0;
    int *array = malloc(capacity * sizeof(int));
    if (array == NULL)
    {
        fclose(file);
        return NULL;
    }
    int value;
    int result;
    while ((result = read_number(file, &value)) == 1)
    {
        if (count == capacity)
        {
            capacity *= 2;
            int *temp = realloc(array, capacity * sizeof(int));
            if (temp == NULL)
            {
                free(array);
                fclose(file);
                return NULL;
            }
            array = temp;
        }
        array[count] = value;
        count++;
    }
    if (result < 0)
    {
        free(array);
        fclose(file);
        return NULL;
    }

    fclose(file);

    *size = count;

    return array;
}
char *read_stdin_line(void)
{
    size_t capacity = 16;
    size_t length = 0;
    char *line = malloc(capacity);
    if (line == NULL)
    {
        return NULL;
    }
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        if (length + 1 >= capacity)
        {
            if (capacity > SIZE_MAX / 2)
            {
                free(line);
                return NULL;
            }
            capacity *= 2;
            char *temp = realloc(line, capacity);
            if (temp == NULL)
            {
                free(line);
                return NULL;
            }
            line = temp;
        }
        line[length] = (char)ch;
        length++;
    }

    if (ch == EOF && length == 0)
    {
        free(line);
        return NULL;
    }

    line[length] = '\0';

    return line;
}
