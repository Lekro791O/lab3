#ifndef DEQUE_H
#define DEQUE_H
typedef struct Node // структура узла
{
    int data;
    struct Node *prev;
    struct Node *next;
} Node;
typedef struct // структура дека
{
    Node *head;
    Node *tail;
    int size;
} Deque;
Node *pop_front_node(Deque *deque);
Node *pop_back_node(Deque *deque);
void push_front_node(Deque *deque, Node *node);
void push_back_node(Deque *deque, Node *node);
Deque *create_deque(void);                          // функция создания дека
void free_deque(Deque *deque);                      // функция освобожжения памяти дека
int push_back(Deque *deque, int value);             // добавление в конец
int push_front(Deque *deque, int value);            // добавление в начало
int pop_front(Deque *deque);                        // удаление их начала
int pop_back(Deque *deque);                         // удаление из конца
Node *get_node(const Deque *deque, int index);      // функция получения указателя на узел(для сортировок)
Deque *copy_deque(const Deque *source);             // функция копирования дека(для сортировок)
int deque_to_array(const Deque *deque, int *array); // доп.функция ради эксперимента в скорости
/*
typedef struct {
    int *data;
    int capacity;
    int front;
    int size;
} Deque;
Deque *create_deque(int initial_capacity);
void free_deque(Deque *deque);
int resize_deque(Deque *deque);
int push_back(Deque *deque, int value);
int push_front(Deque *deque, int value);
int pop_front(Deque *deque);
int pop_back(Deque *deque);
int deque_to_array(const Deque *deque, int *array);
*/
#endif