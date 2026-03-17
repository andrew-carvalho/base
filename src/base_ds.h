#ifndef BASE_DS
#define BASE_DS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// NOTE(andrew): Vector (Dynamic array)
#define BASE_VECTOR_INITIAL_CAPACITY 2
#define BASE_VECTOR_GROW_FACTOR 2

typedef struct
{
    size_t size;
    size_t capacity;
} base_VectorHeader;

#ifdef BASE_DS_IMPLEMENTATION

#define base_vector_create(vector)                                                                                        \
    do                                                                                                                    \
    {                                                                                                                     \
        base_VectorHeader *header = malloc(sizeof(base_VectorHeader) + sizeof(*(vector)) * BASE_VECTOR_INITIAL_CAPACITY); \
        header->capacity = BASE_VECTOR_INITIAL_CAPACITY;                                                                  \
        header->size = 0;                                                                                                 \
        (vector) = (void *)(header + 1);                                                                                  \
    } while (0)

#define base_vector_destroy(vector) free((base_VectorHeader *)(vector) - 1)

#define base_vector_size(vector) ((base_VectorHeader *)(vector) - 1)->size

#define base_vector_push(vector, item)                                                                  \
    do                                                                                                  \
    {                                                                                                   \
        if ((vector) == NULL)                                                                           \
        {                                                                                               \
            base_vector_create((vector));                                                               \
        }                                                                                               \
        base_VectorHeader *header = (base_VectorHeader *)(vector) - 1;                                  \
        if (header->size >= header->capacity)                                                           \
        {                                                                                               \
            header->capacity *= BASE_VECTOR_GROW_FACTOR;                                                \
            header = realloc(header, sizeof(base_VectorHeader) + sizeof(*(vector)) * header->capacity); \
        }                                                                                               \
        (vector)[header->size++] = (item);                                                              \
    } while (0)

#define base_vector_pop(vector, removed_item)                                                            \
    do                                                                                                   \
    {                                                                                                    \
        base_VectorHeader *header = (base_VectorHeader *)(vector) - 1;                                   \
        if (header->size <= 0)                                                                           \
        {                                                                                                \
            fprintf(stderr, "[ERROR %s:%d] Cannot remove from empty vector\n", __FILE_NAME__, __LINE__); \
            exit(1);                                                                                     \
        }                                                                                                \
        (removed_item) = (vector)[(header->size--) - 1];                                                 \
    } while (0)

#define base_vector_get_at(vector, index, item)                                                                                                \
    do                                                                                                                                         \
    {                                                                                                                                          \
        base_VectorHeader *header = (base_VectorHeader *)(vector) - 1;                                                                         \
        if (index >= header->size || index < 0)                                                                                                \
        {                                                                                                                                      \
            fprintf(stderr, "[ERROR %s:%d] Index out of bounds, vector size %zu, index %d\n", __FILE_NAME__, __LINE__, header->size, (index)); \
            exit(1);                                                                                                                           \
        }                                                                                                                                      \
        (item) = (vector)[(index)];                                                                                                            \
    } while (0)

#define base_vector_pop_at(vector, index, removed_item)                                                                                        \
    do                                                                                                                                         \
    {                                                                                                                                          \
        base_VectorHeader *header = (base_VectorHeader *)(vector) - 1;                                                                         \
        if ((index) >= header->size || (index) < 0)                                                                                            \
        {                                                                                                                                      \
            fprintf(stderr, "[ERROR %s:%d] Index out of bounds, vector size %zu, index %d\n", __FILE_NAME__, __LINE__, header->size, (index)); \
            exit(1);                                                                                                                           \
        }                                                                                                                                      \
        if ((index) == header->size - 1)                                                                                                       \
        {                                                                                                                                      \
            base_vector_pop((vector), (removed_item));                                                                                         \
        }                                                                                                                                      \
        else                                                                                                                                   \
        {                                                                                                                                      \
            size_t size = (header->size - (index) + 1);                                                                                        \
            void *destination = (vector) + (index);                                                                                            \
            void *source = (vector) + (index) + 1;                                                                                             \
            memmove(destination, source, size);                                                                                                \
            header->size--;                                                                                                                    \
        }                                                                                                                                      \
    } while (0)

#define base_vector_push_at(vector, index, item)                                                                                               \
    do                                                                                                                                         \
    {                                                                                                                                          \
        if ((vector) == NULL)                                                                                                                  \
        {                                                                                                                                      \
            base_vector_create((vector));                                                                                                      \
        }                                                                                                                                      \
        base_VectorHeader *header = (base_VectorHeader *)(vector) - 1;                                                                         \
        if ((index) > header->size)                                                                                                            \
        {                                                                                                                                      \
            fprintf(stderr, "[ERROR %s:%d] Index out of bounds, vector size %zu, index %d\n", __FILE_NAME__, __LINE__, header->size, (index)); \
            exit(1);                                                                                                                           \
        }                                                                                                                                      \
        if (header->size >= header->capacity)                                                                                                  \
        {                                                                                                                                      \
            header->capacity *= BASE_VECTOR_GROW_FACTOR;                                                                                       \
            header = realloc(header, sizeof(base_VectorHeader) + sizeof(*(vector)) * header->capacity);                                        \
        }                                                                                                                                      \
        size_t size = header->size - (index);                                                                                                  \
        void *source = (vector) + index;                                                                                                       \
        void *destination = (vector) + index + 1;                                                                                              \
        memmove(destination, source, size);                                                                                                    \
        *((vector) + index) = (item);                                                                                                          \
        header->size++;                                                                                                                        \
    } while (0)

#endif
#endif
