#include <stdio.h>

#define BASE_VECTOR_IMPLEMENTATION
#include "../src/base_vector.h"

int main(void)
{
    int *numbers = NULL;
    base_vector_create(numbers);
    base_vector_push(numbers, 10);
    base_vector_push(numbers, 20);
    base_vector_push(numbers, 30);
    base_vector_push(numbers, 40);
    base_vector_push(numbers, 50);

    for (size_t i = 0; i < base_vector_size(numbers); i++)
    {
        printf("[%zu] %d\n", i, numbers[i]);
    }

    int removed_item = 0;
    base_vector_pop(numbers, removed_item);
    printf("removed: %d\n", removed_item);

    int item = 0;
    base_vector_get_at(numbers, 2, item);
    printf("item at [2] = %d\n", item);

    base_vector_push_at(numbers, 1, 60);

    for (size_t i = 0; i < base_vector_size(numbers); i++)
    {
        printf("[%zu] %d\n", i, numbers[i]);
    }

    base_vector_destroy(numbers);
    return 0;
}
