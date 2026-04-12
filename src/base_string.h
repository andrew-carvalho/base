#ifndef BASE_STRING_H
#define BASE_STRING_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>

typedef struct
{
    char *data;
    size_t size;
} base_StringView;

typedef struct
{
    char *data;
    size_t index;
    size_t size;
} base_StringBuilder;

base_StringView base_sv_from_cstr(char *string);
base_StringView base_sv_from_file(char *filepath);
char *base_sv_to_cstr(base_StringView input);
int base_sv_to_int(base_StringView input);
bool base_sv_compare(base_StringView a, base_StringView b);
void base_sv_trim_left_char(base_StringView *input, char symbol);
void base_sv_trim_right_char(base_StringView *input, char symbol);
void base_sv_trim_spaces(base_StringView *input);
base_StringView base_sv_chop_by(base_StringView *input, char symbol);
base_StringView base_sv_chop_by_line(base_StringView *input);
base_StringView base_sv_chop_by_space(base_StringView *input);
void base_sv_print(base_StringView input);
void base_sv_println(base_StringView input);
base_StringView base_sv_append(base_StringView first_string, base_StringView second_string);

base_StringBuilder base_sb_create(size_t size);
void base_sb_append_sv(base_StringBuilder *builder, base_StringView string);
void base_sb_append_cstr(base_StringBuilder *builder, char *string);
base_StringView base_sb_to_sv(base_StringBuilder *builder);
char *base_sb_to_cstr(base_StringBuilder *builder);
void base_sb_destroy(base_StringBuilder *builder);

#ifdef BASE_STRING_IMPLEMENTATION
base_StringView base_sv_from_cstr(char *string)
{
    return (base_StringView){
        .data = string,
        .size = strlen(string)};
}

base_StringView base_sv_from_file(char *file_path)
{
    base_StringView output = {0};

    FILE *file = fopen(file_path, "r");
    if (file == NULL)
    {
        return output;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *buffer = malloc(sizeof(char) * file_size);
    fread(buffer, 1, file_size, file);

    fclose(file);

    output.data = buffer;
    output.size = file_size;
    return output;
}

char *base_sv_to_cstr(base_StringView input)
{
    char *string = (char *)malloc(sizeof(char) * input.size + 1);
    sprintf(string, "%.*s", (int)input.size, input.data);
    return string;
}

int base_sv_to_int(base_StringView input)
{
    bool negative = false;
    int start = 0;
    int result = 0;

    if (*input.data == '-')
    {
        negative = true;
        start = 1;
    }

    for (int i = start; i < input.size; i++)
    {
        if (*(input.data + i) < '0' || *(input.data + i) > '9')
        {
            return -1;
        }

        result *= 10;
        result += *(input.data + i) - '0';
    }

    if (negative)
    {
        result = -result;
    }

    return result;
}

bool base_sv_compare(base_StringView a, base_StringView b)
{
    if (a.size != b.size)
    {
        return false;
    }

    for (size_t i = 0; i < a.size; i++)
    {
        if (*(a.data + i) != *(b.data + i))
        {
            return false;
        }
    }

    return true;
}

void base_sv_trim_left_char(base_StringView *input, char symbol)
{
    if (input->size <= 0)
    {
        return;
    }

    while (*input->data == symbol)
    {
        input->data++;
        input->size--;
    }
}

void base_sv_trim_right_char(base_StringView *input, char symbol)
{
    if (input->size <= 0)
    {
        return;
    }

    while (*(input->data + input->size - 1) == symbol)
    {
        input->size--;
    }
}

void base_sv_trim_spaces(base_StringView *input)
{
    base_sv_trim_left_char(input, ' ');
    base_sv_trim_right_char(input, ' ');
}

base_StringView base_sv_chop_by(base_StringView *input, char delimiter)
{
    base_StringView output = {0};
    for (int i = 0; i < input->size; i++)
    {
        if (input->data[i] == delimiter)
        {
            output.data = input->data;
            output.size = i;

            input->data += i + 1;
            input->size -= i + 1;
            break;
        }
    }
    return output;
}

base_StringView base_sv_chop_by_line(base_StringView *input)
{
    return base_sv_chop_by(input, '\n');
}

base_StringView base_sv_chop_by_space(base_StringView *input)
{
    return base_sv_chop_by(input, ' ');
}

void base_sv_print(base_StringView input)
{
    printf("%.*s", (int)input.size, input.data);
}

void base_sv_println(base_StringView input)
{
    printf("%.*s\n", (int)input.size, input.data);
}

base_StringView base_sv_append(base_StringView first_string, base_StringView second_string)
{
    size_t new_size = first_string.size + second_string.size;

    char *buffer = malloc(sizeof(char) * new_size);
    memcpy(buffer, first_string.data, first_string.size);
    memcpy(buffer + first_string.size, second_string.data, second_string.size);

    return (base_StringView){
        .data = buffer,
        .size = new_size,
    };
}

base_StringBuilder base_sb_create(size_t size)
{
    return (base_StringBuilder){
        .data = malloc(sizeof(char) * size),
        .index = 0,
        .size = size,
    };
}

void base_sb_append_sv(base_StringBuilder *builder, base_StringView string)
{
    if (builder->index + string.size > builder->size)
    {
        return;
    }

    memcpy(builder->data + builder->index, string.data, string.size);
    builder->index += string.size;
}

void base_sb_append_cstr(base_StringBuilder *builder, char *string)
{
    if (builder->index + strlen(string) > builder->size)
    {
        return;
    }

    memcpy(builder->data + builder->index, string, strlen(string));
    builder->index += strlen(string);
}

base_StringView base_sb_to_sv(base_StringBuilder *builder)
{
    int new_size = builder->index;
    char *buffer = malloc(sizeof(char) * builder->index);
    memcpy(buffer, builder->data, new_size);
    return (base_StringView){
        .data = buffer,
        .size = new_size,
    };
}

char *base_sb_to_cstr(base_StringBuilder *builder)
{
    int new_size = builder->index + 1;
    char *string = malloc(sizeof(char) * new_size);
    memcpy(string, builder->data, new_size);
    return string;
}

void base_sb_destroy(base_StringBuilder *builder)
{
    builder->index = 0;
    builder->size = 0;
    free(builder->data);
}
#endif
#endif
