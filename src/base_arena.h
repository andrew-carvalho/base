#ifndef BASE_ARENA_H
#define BASE_ARENA_H

#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    char *data;
    size_t size;
    size_t capacity;
    size_t save_point;
} base_Arena;

base_Arena base_arena_reserve(size_t capacity);
void *base_arena_alloc(base_Arena *arena, size_t size);
void base_arena_clear(base_Arena *arena);
void base_arena_free(base_Arena *arena);
void base_arena_save(base_Arena *arena);
void base_arena_restore(base_Arena *arena);

#ifdef BASE_ARENA_IMPLEMENTATION
base_Arena base_arena_reserve(size_t capacity)
{
    char *data = (char *)malloc(capacity);
    return (base_Arena){
        .data = data,
        .size = 0,
        .capacity = capacity,
        .save_point = 0,
    };
}

void *base_arena_alloc(base_Arena *arena, size_t size)
{
    if (arena->size + size > arena->capacity)
    {
        return NULL;
    }

    void *address = NULL;
    if (size == 0)
    {
        address = arena->data;
    }
    else
    {
        address = (arena->data + arena->size);
    }
    arena->size += size;
    return address;
}

void base_arena_clear(base_Arena *arena)
{
    arena->size = 0;
}

void base_arena_free(base_Arena *arena)
{
    if (arena->data)
    {
        free(arena->data);
    }
    arena->size = 0;
    arena->capacity = 0;
    arena->save_point = 0;
}

void base_arena_save(base_Arena *arena)
{
    arena->save_point = arena->size;
}

void base_arena_restore(base_Arena *arena)
{
    arena->size = arena->save_point;
}
#endif
#endif
