#include <stdio.h>

#define BASE_ARENA_IMPLEMENTATION
#include "../src/base_arena.h"

typedef struct
{
    int value;
    char *name;
} Example;

int main(void)
{
    base_Arena arena = base_arena_reserve(sizeof(Example) * 2);

    Example *example1 = base_arena_alloc(&arena, sizeof(Example));
    example1->value = 10;
    example1->name = "Andrew";

    Example *example2 = base_arena_alloc(&arena, sizeof(Example));
    example2->value = 20;
    example2->name = "Test";

    printf("%s -> %d\n", example1->name, example1->value);
    printf("%s -> %d\n", example2->name, example2->value);

    base_arena_free(&arena);
}
