#include <stddef.h>
#include "sorting.h"
#include "deque.h"

void bubble_sort(Deque *deque)
{
    if (deque == NULL || deque->size < 2)
    {
        return;
    }

    int size = deque->size;
    int swapped;

    do
    {
        Deque pass = {NULL, NULL, 0};
        Node *current = pop_front_node(deque);
        swapped = 0;

        for (int i = 1; i < size; i++)
        {
            Node *next = pop_front_node(deque);

            if (current->data > next->data)
            {
                push_back_node(&pass, next);
                swapped = 1;
            }
            else
            {
                push_back_node(&pass, current);
                current = next;
            }
        }

        push_back_node(&pass, current);

        while (pass.size > 0)
        {
            push_back_node(deque, pop_front_node(&pass));
        }

    } while (swapped);
}
static void swap_nodes(Deque *deque, int i, int j)
{
    if (i == j)
    {
        return;
    }

    if (i > j)
    {
        int temp = i;
        i = j;
        j = temp;
    }

    Deque prefix = {NULL, NULL, 0};
    Deque middle = {NULL, NULL, 0};

    for (int k = 0; k < i; k++)
    {
        push_back_node(&prefix, pop_front_node(deque));
    }

    Node *first = pop_front_node(deque);

    for (int k = i + 1; k < j; k++)
    {
        push_back_node(&middle, pop_front_node(deque));
    }

    Node *second = pop_front_node(deque);

    push_front_node(deque, first);

    while (middle.size > 0)
    {
        push_front_node(deque, pop_back_node(&middle));
    }

    push_front_node(deque, second);

    while (prefix.size > 0)
    {
        push_front_node(deque, pop_back_node(&prefix));
    }
}
static void heapify(Deque *deque, int heap_size, int root)
{
    int largest = root;

    if (root >= heap_size / 2)
    {
        return;
    }

    int left = 2 * root + 1;
    int right = left + 1;

    Node *root_node = get_node(deque, root);

    if (left < heap_size)
    {
        Node *left_node = get_node(deque, left);

        if (left_node->data > root_node->data)
        {
            largest = left;
        }
    }
    if (right < heap_size)
    {
        Node *right_node = get_node(deque, right);
        Node *largest_node = get_node(deque, largest);

        if (right_node->data > largest_node->data)
        {
            largest = right;
        }
    }
        if (largest != root)
        {
            swap_nodes(deque, root, largest);
            heapify(deque, heap_size, largest);
        }
}
void heap_sort(Deque *deque)
{
    if (deque == NULL || deque->size < 2)
    {
        return;
    }

    for (int i = deque->size / 2 - 1; i >= 0; i--)
    {
        heapify(deque, deque->size, i);
    }

    for (int i = deque->size - 1; i > 0; i--)
    {
        swap_nodes(deque, 0, i);

        heapify(deque, i, 0);
    }
}
static void heapify_array(int *array, int size, int root)
{
    int largest = root;
    int left = 2 * root + 1;
    int right = 2 * root + 2;
    if (left < size && array[left] > array[largest])
    {
        largest = left;
    }
    if (right < size && array[right] > array[largest])
    {
        largest = right;
    }
    if (largest != root)
    {
        int temp = array[root];
        array[root] = array[largest];
        array[largest] = temp;
        heapify_array(array, size, largest);
    }
}
void heap_sort_array(int *array, int size)
{
    if (array == NULL || size < 2)
    {
        return;
    }
    for (int i = size / 2 - 1; i >= 0; i--)
    {
        heapify_array(array, size, i);
    }
    for (int i = size - 1; i > 0; i--)
    {
        int temp = array[0];
        array[0] = array[i];
        array[i] = temp;

        heapify_array(array, i, 0);
    }
}