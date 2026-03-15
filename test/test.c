#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BASE_DS_IMPLEMENTATION
#include "../src/base_ds.h"

#define BASE_VECTOR_INITIAL_CAPACITY 2
#define BASE_VECTOR_GROW_FACTOR 2

typedef struct
{
    int *items;
    size_t size;
    size_t capacity;
} Vector;

void base_vector_realloc(Vector *vector)
{
    size_t new_capacity;
    if (vector->capacity == 0)
    {
        new_capacity = BASE_VECTOR_INITIAL_CAPACITY;
    }
    else
    {
        new_capacity = vector->capacity * BASE_VECTOR_GROW_FACTOR;
    }
    vector->items = (int *)realloc(vector->items, sizeof(int) * new_capacity);
    vector->capacity = new_capacity;
}

Vector base_vector_create()
{
    Vector vector = {0};
    base_vector_realloc(&vector);
    return vector;
}

void base_vector_append(Vector *vector, int item)
{
    if (vector->size + 1 > vector->capacity)
    {
        base_vector_realloc(vector);
    }

    *(vector->items + vector->size++) = item;
}

void base_vector_insert(Vector *vector, int item, int index)
{
    if (index > vector->size || index < 0)
    {
        fprintf(stderr, "[ERROR %s:%d] Vector out of bound acess: index %d vector size %zu\n", __FILE_NAME__, __LINE__, index, vector->size);
        exit(1);
    }

    if (vector->size + 1 > vector->capacity)
    {
        base_vector_realloc(vector);
    }

    if (index == vector->size)
    {
        base_vector_append(vector, item);
        return;
    }

    if (vector->size > 1)
    {
        size_t size = sizeof(int) * vector->size;
        void *source = vector->items + index;
        void *destination = vector->items + index + 1;
        memmove(destination, source, size);
    }

    *(vector->items + index) = item;
    vector->size++;
}

void base_vector_remove_at(Vector *vector, int index)
{
    if (index >= vector->size || index < 0)
    {
        fprintf(stderr, "[ERROR %s:%d] Vector out of bound acess: index %d vector size %zu\n", __FILE_NAME__, __LINE__, index, vector->size);
        exit(1);
    }

    size_t size = sizeof(int) * (vector->size - index + 1);
    void *source = vector->items + index + 1;
    void *destination = vector->items + index;
    memmove(destination, source, size);
    vector->size--;
}

int base_vector_get_at(Vector *vector, int index)
{
    if (index > vector->size)
    {
        fprintf(stderr, "[ERROR %s:%d] Vector out of bound acess: index %d vector size %zu\n", __FILE_NAME__, __LINE__, index, vector->size);
        exit(1);
    }
    return vector->items[index];
}

void base_vector_print(Vector *vector)
{
    printf("size: %zu\tcapacity: %zu\n", vector->size, vector->capacity);

    for (size_t i = 0; i < vector->size; i++)
    {
        printf("[%zu] -> %d\n", i, vector->items[i]);
    }
}

int main(void)
{
    Vector vector = base_vector_create();
    for (int i = 0; i < 6; i++)
    {
        base_vector_append(&vector, i);
    }
    base_vector_remove_at(&vector, 2);
    base_vector_print(&vector);

    base_vector_insert(&vector, 10, 2);
    base_vector_print(&vector);

    return 0;
}
