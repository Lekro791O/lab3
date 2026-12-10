#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "benchmark.h"
#include "deque.h"
#include "sorting.h"

int run_benchmark(const char *filename)
{
    int sizes[] = {5000, 7500, 12500, 25000, 50000, 100000};
    int count = sizeof(sizes) / sizeof(sizes[0]);

    FILE *file = fopen(filename, "w");

    if (file == NULL)
    {
        return 0;
    }

    fprintf(file, "Size,BubbleSort,HeapSort,HeapSortArray\n");
    srand(1);

    for (int i = 0; i < count; i++)
    {
        Deque *deque = create_deque();

        if (deque == NULL)
        {
            fclose(file);
            return 0;
        }

        for (int j = 0; j < sizes[i]; j++)
        {
            int value = rand() % 10000;

            if (!push_back(deque, value))
            {
                free_deque(deque);
                fclose(file);
                return 0;
            }
        }

        Deque *bubble_deque = copy_deque(deque);
        Deque *heap_deque = copy_deque(deque);

        if (bubble_deque == NULL || heap_deque == NULL)
        {
            free_deque(deque);
            free_deque(bubble_deque);
            free_deque(heap_deque);
            fclose(file);
            return 0;
        }
        int *array = malloc(sizes[i] * sizeof(int));

        if (array == NULL)
        {
            free_deque(deque);
            free_deque(bubble_deque);
            free_deque(heap_deque);
            fclose(file);
            return 0;
        }

        if (!deque_to_array(deque, array))
        {
            free(array);
            free_deque(deque);
            free_deque(bubble_deque);
            free_deque(heap_deque);
            fclose(file);
            return 0;
        }
        clock_t start = clock();
        bubble_sort(bubble_deque);
        clock_t end = clock();

        double bubble_time =
            (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;

        start = clock();
        heap_sort(heap_deque);
        end = clock();

        double heap_time =
            (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;

        start = clock();
        heap_sort_array(array, sizes[i]);
        end = clock();

        double heap_array_time =
            (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
        fprintf(file, "%d,%.3f,%.3f,%.3f\n", sizes[i], bubble_time, heap_time, heap_array_time);

        free_deque(deque);
        free_deque(bubble_deque);
        free_deque(heap_deque);
        free(array);
    }

    fclose(file);

    return 1;
}
