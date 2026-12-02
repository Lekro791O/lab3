#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>

#include "deque.h"
#include "sorting.h"
#include "file.h"
#include "benchmark.h"

int main(int argc, char *argv[])
{
    if (argc == 1)
    {
        char answer = 'y';

        do
        {
            Deque *deque = create_deque();

            if (deque == NULL)
            {
                printf("Ошибка создания дека\n");
                return 1;
            }

            printf("Введите целые числа через пробел:\n");

            char *input = read_stdin_line();

            if (input == NULL)
            {
                printf("Ошибка ввода\n");
                free_deque(deque);
                return 1;
            }

            int input_error = 0;
            char *token = strtok(input, " \t\r\n");

            while (token != NULL)
            {
                char *endptr;
                errno = 0;

                long value = strtol(token, &endptr, 10);

                if (endptr == token || *endptr != '\0' ||
                    errno == ERANGE || value < INT_MIN || value > INT_MAX)
                {
                    printf("Некорректное число: %s\n", token);
                    input_error = 1;
                    break;
                }

                if (!push_back(deque, (int)value))
                {
                    printf("Ошибка добавления элемента\n");
                    free(input);
                    free_deque(deque);
                    return 1;
                }

                token = strtok(NULL, " \t\r\n");
            }
            free(input);

            if (input_error || deque->size == 0)
            {
                if (!input_error)
                {
                    printf("Вы не ввели ни одного числа\n");
                }

                free_deque(deque);
                printf("Попробуйте ещё раз.\n");
                answer = 'y';
                continue;
            }

            Deque *bubble_deque = copy_deque(deque);
            Deque *heap_deque = copy_deque(deque);

            if (bubble_deque == NULL || heap_deque == NULL)
            {
                printf("Ошибка копирования дека\n");

                free_deque(deque);
                free_deque(bubble_deque);
                free_deque(heap_deque);

                return 1;
            }

            bubble_sort(bubble_deque);
            heap_sort(heap_deque);

            printf("Исходная последовательность:\n");

            for (Node *current = deque->head;
                 current != NULL;
                 current = current->next)
            {
                printf("%d ", current->data);
            }

            printf("\n");

            printf("Bubble Sort:\n");

            for (Node *current = bubble_deque->head;
                 current != NULL;
                 current = current->next)
            {
                printf("%d ", current->data);
            }

            printf("\n");

            printf("Heap Sort:\n");

            for (Node *current = heap_deque->head;
                 current != NULL;
                 current = current->next)
            {
                printf("%d ", current->data);
            }

            printf("\n");

            if (!write_deque("original.txt", deque))
            {
                printf("Ошибка сохранения исходного дека\n");

                free_deque(deque);
                free_deque(bubble_deque);
                free_deque(heap_deque);

                return 1;
            }

            if (!write_deque("sorted.txt", bubble_deque))
            {
                printf("Ошибка сохранения отсортированного дека\n");

                free_deque(deque);
                free_deque(bubble_deque);
                free_deque(heap_deque);

                return 1;
            }

            printf("Последовательности сохранены в файлы.\n");

            free_deque(deque);
            free_deque(bubble_deque);
            free_deque(heap_deque);

            while (1)
            {
                printf("Хотите повторить? (Y/n): ");

                char *answer_input = read_stdin_line();

                if (answer_input == NULL)
                {
                    answer = 'n';
                    break;
                }

                char *start = answer_input;

                while (*start == ' ' || *start == '\t')
                {
                    start++;
                }

                char *end = start + strlen(start);

                while (end > start &&
                       (end[-1] == ' ' || end[-1] == '\t' ||
                        end[-1] == '\r'))
                {
                    end--;
                }

                *end = '\0';

                if (*start == '\0')
                {
                    answer = 'y';
                    free(answer_input);
                    break;
                }

                if ((start[0] == 'y' || start[0] == 'Y' ||
                     start[0] == 'n' || start[0] == 'N') &&
                    start[1] == '\0')
                {
                    answer = start[0];
                    free(answer_input);
                    break;
                }

                printf("Введите Y или N\n");
                free(answer_input);
            }

        } while (answer == 'y' || answer == 'Y');
    }
    else if (argc == 3 && strcmp(argv[1], "--file") == 0)
    {
        Deque *deque = read_deque(argv[2]);

        if (deque == NULL)
        {
            printf("Ошибка чтения файла\n");
            return 1;
        }

        Deque *sorted = copy_deque(deque);

        if (sorted == NULL)
        {
            printf("Ошибка копирования дека\n");
            free_deque(deque);
            return 1;
        }

        bubble_sort(sorted);

        printf("Исходная последовательность:\n");

        for (Node *current = deque->head;
             current != NULL;
             current = current->next)
        {
            printf("%d ", current->data);
        }

        printf("\n");

        printf("Отсортированная последовательность:\n");

        for (Node *current = sorted->head;
             current != NULL;
             current = current->next)
        {
            printf("%d ", current->data);
        }

        printf("\n");

        free_deque(deque);
        free_deque(sorted);
    }
    else if (argc == 3 && strcmp(argv[1], "--benchmark") == 0)
    {
        if (!run_benchmark(argv[2]))
        {
            printf("Ошибка выполнения бенчмарка\n");
            return 1;
        }

        printf("Результаты сохранены в файл %s\n", argv[2]);
    }
    else
    {
        printf("Использование:\n");
        printf("  .\\lab3.exe\n");
        printf("  .\\lab3.exe --file <filename>\n");
        printf("  .\\lab3.exe --benchmark <filename>\n");

        return 1;
    }

    return 0;
}
