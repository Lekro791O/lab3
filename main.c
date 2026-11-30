#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>

#include "deque.h"
#include "sorting.h"
#include "file.h"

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

            char input[1024];

            printf("Введите целые числа через пробел:\n");

            if (fgets(input, sizeof(input), stdin) == NULL)
            {
                printf("Ошибка ввода\n");
                free_deque(deque);
                return 1;
            }

            int input_error = 0;
            char *token = strtok(input, " \t\n");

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
                    free_deque(deque);
                    return 1;
                }

                token = strtok(NULL, " \t\n");
            }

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

            char answer_input[16];

            printf("Хотите повторить? (Y/n): ");

            if (fgets(answer_input, sizeof(answer_input), stdin) == NULL)
            {
                break;
            }

            if (answer_input[0] == '\n')
            {
                answer = 'y';
            }
            else
            {
                answer = answer_input[0];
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
    else
    {
        printf("Использование:\n");
        printf("  .\\lab3.exe\n");
        printf("  .\\lab3.exe --file <filename>\n");

        return 1;
    }

    return 0;
}
