#include <stdlib.h>
#include <limits.h>
#include <stdint.h>
#include "deque.h"
Deque *create_deque(void)
{
    Deque *deque = malloc(sizeof(Deque));
    if (deque == NULL)
    {
        return NULL;
    }
    deque->head = NULL;
    deque->tail = NULL;
    deque->size = 0;

    return deque;
}
void free_deque(Deque *deque)
{
    if (deque == NULL)
    {
        return;
    }
    Node *current = deque->head;
    while (current != NULL)
    {
        Node *next = current->next;
        free(current);
        current = next;
    }
    free(deque);
}
int push_back(Deque *deque, int value)
{
    if (deque == NULL)
    {
        return 0;
    }
    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL)
    {
        return 0;
    }
    new_node->data = value;
    new_node->next = NULL;
    new_node->prev = deque->tail;
    if (deque->tail == NULL)
    {
        deque->head = new_node;
    }
    else
    {
        deque->tail->next = new_node;
    }
    deque->tail = new_node;
    deque->size++;

    return 1;
}
int push_front(Deque *deque, int value)
{
    if (deque == NULL)
    {
        return 0;
    }
    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL)
    {
        return 0;
    }
    new_node->data = value;
    new_node->prev = NULL;
    new_node->next = deque->head;
    if (deque->head == NULL)
    {
        deque->tail = new_node;
    }
    else
    {
        deque->head->prev = new_node;
    }
    deque->head = new_node;
    deque->size++;
    return 1;
}
int pop_front(Deque *deque)
{
    if (deque == NULL || deque->head == NULL)
    {
        return 0;
    }
    Node *temp = deque->head;
    deque->head = deque->head->next;
    if (deque->head == NULL)
    {
        deque->tail = NULL;
    }
    else
    {
        deque->head->prev = NULL;
    }
    free(temp);
    deque->size--;
    return 1;
}
int pop_back(Deque *deque)
{
    if (deque == NULL || deque->tail == NULL)
    {
        return 0;
    }

    Node *temp = deque->tail;

    deque->tail = deque->tail->prev;

    if (deque->tail == NULL)
    {
        deque->head = NULL;
    }
    else
    {
        deque->tail->next = NULL;
    }

    free(temp);
    deque->size--;

    return 1;
}
Node *get_node(const Deque *deque, int index)
{
    if (deque == NULL || index < 0 || index >= deque->size)
    {
        return NULL;
    }
    Node *current = deque->head;

    for (int i = 0; i < index; i++)
    {
        current = current->next;
    }

    return current;
}
Deque *copy_deque(const Deque *source)
{
    if (source == NULL)
    {
        return NULL;
    }
    Deque *copy = create_deque();
    if (copy == NULL)
    {
        return NULL;
    }
    Node *current = source->head;
    while (current != NULL)
    {
        if (!push_back(copy, current->data))
        {
            free_deque(copy);
            return NULL;
        }
        current = current->next;
    }
    return copy;
}
int deque_to_array(const Deque *deque, int *array)
{
    if (deque == NULL || array == NULL)
    {
        return 0;
    }

    Node *current = deque->head;

    for (int i = 0; i < deque->size; i++)
    {
        array[i] = current->data;
        current = current->next;
    }

    return 1;
}
Node *pop_front_node(Deque *deque) // отсюда
{
    if (deque == NULL || deque->head == NULL)
    {
        return NULL;
    }

    Node *node = deque->head;
    deque->head = node->next;

    if (deque->head == NULL)
    {
        deque->tail = NULL;
    }
    else
    {
        deque->head->prev = NULL;
    }

    node->prev = NULL;
    node->next = NULL;
    deque->size--;

    return node;
}
Node *pop_back_node(Deque *deque)
{
    if (deque == NULL || deque->tail == NULL)
    {
        return NULL;
    }

    Node *node = deque->tail;
    deque->tail = node->prev;

    if (deque->tail == NULL)
    {
        deque->head = NULL;
    }
    else
    {
        deque->tail->next = NULL;
    }

    node->prev = NULL;
    node->next = NULL;
    deque->size--;

    return node;
}
void push_front_node(Deque *deque, Node *node)
{
    node->prev = NULL;
    node->next = deque->head;

    if (deque->head == NULL)
    {
        deque->tail = node;
    }
    else
    {
        deque->head->prev = node;
    }

    deque->head = node;
    deque->size++;
}
void push_back_node(Deque *deque, Node *node)
{
    node->next = NULL;
    node->prev = deque->tail;

    if (deque->tail == NULL)
    {
        deque->head = node;
    }
    else
    {
        deque->tail->next = node;
    }

    deque->tail = node;
    deque->size++;
}
/*
Deque *create_deque(int initial_capacity)
{
    if (initial_capacity <= 0)
    {
        return NULL;
    }

    if ((size_t)initial_capacity > SIZE_MAX / sizeof(int))
    {
        return NULL;
    }

    Deque *deque = malloc(sizeof(Deque));
    if (deque == NULL)
    {
        return NULL;
    }

    deque->data = malloc((size_t)initial_capacity * sizeof(int));
    if (deque->data == NULL)
    {
        free(deque);
        return NULL;
    }

    deque->capacity = initial_capacity;
    deque->front = 0;
    deque->size = 0;

    return deque;
}

void free_deque(Deque *deque)
{
    if (deque == NULL)
    {
        return;
    }

    free(deque->data);
    free(deque);
}

int resize_deque(Deque *deque)
{
    if (deque == NULL)
    {
        return 0;
    }

    if (deque->capacity > INT_MAX / 2)
    {
        return 0;
    }

    int new_capacity = deque->capacity * 2;

    if ((size_t)new_capacity > SIZE_MAX / sizeof(int))
    {
        return 0;
    }

    int *new_data = malloc((size_t)new_capacity * sizeof(int));
    if (new_data == NULL)
    {
        return 0;
    }

    for (int i = 0; i < deque->size; i++)
    {
        size_t old = ((size_t)deque->front + (size_t)i) % (size_t)deque->capacity;   // почитать про формулу!!!
        new_data[i] = deque->data[old];
    }

    free(deque->data);

    deque->data = new_data;
    deque->capacity = new_capacity;
    deque->front = 0;

    return 1;
}

int push_back(Deque *deque, int value)
{
    if (deque == NULL)
    {
        return 0;
    }

    if (deque->size == deque->capacity)
    {
        if (!resize_deque(deque))
        {
            return 0;
        }
    }

    size_t index = ((size_t)deque->front + (size_t)deque->size)
                   % (size_t)deque->capacity;

    deque->data[index] = value;
    deque->size++;

    return 1;
}

int push_front(Deque *deque, int value)
{
    if (deque == NULL)
    {
        return 0;
    }

    if (deque->size == deque->capacity)
    {
        if (!resize_deque(deque))
        {
            return 0;
        }
    }

    if (deque->front == 0)
    {
        deque->front = deque->capacity - 1;
    }
    else
    {
        deque->front--;
    }

    deque->data[deque->front] = value;
    deque->size++;

    return 1;
}

int pop_front(Deque *deque)
{
    if (deque == NULL || deque->size == 0)
    {
        return 0;
    }

    deque->front = (deque->front + 1) % deque->capacity;
    deque->size--;

    return 1;
}

int pop_back(Deque *deque)
{
    if (deque == NULL || deque->size == 0)
    {
        return 0;
    }

    deque->size--;

    return 1;
}

int deque_to_array(const Deque *deque, int *array)
{
    if (deque == NULL || array == NULL)
    {
        return 0;
    }

    for (int i = 0; i < deque->size; i++)
    {
        size_t index = ((size_t)deque->front + (size_t)i) % (size_t)deque->capacity; // почитать про формулу!!!
        array[i] = deque->data[index];
    }

    return 1;
}
*/