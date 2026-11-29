#include <stddef.h>
#include "sorting.h"
#include "deque.h"


void bubble_sort(Deque *deque)
{
    if (deque == NULL || deque->size < 2)
    {
        return;
    }
    int swapped;
    Node *end = NULL;
    do
    {
        swapped = 0;
        Node *current = deque->head;
        while (current->next != end)
        {
            if (current->data > current->next->data)
            {
                int temp = current->data;
                current->data = current->next->data;
                current->next->data = temp;
                swapped = 1;
            }
            current = current->next;
        }
        end = current;
    } while (swapped);
}
static void heapify(Deque *deque, int heap_size, int root)
{
    int largest = root;

    int left = 2 * root + 1;
    int right = 2 * root + 2;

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
        Node *a = get_node(deque, root);
        Node *b = get_node(deque, largest);

        int temp = a->data;
        a->data = b->data;
        b->data = temp;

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
        Node *root = get_node(deque, 0);
        Node *last = get_node(deque, i);

        int temp = root->data;
        root->data = last->data;
        last->data = temp;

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