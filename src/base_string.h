#ifndef BASE_STRING_H
#define BASE_STRING_H

#include <stdio.h>
#include <string.h>

typedef struct
{
    char *data;
    size_t size;
} base_StringView;

base_StringView base_sv_from_cstr(char *string);
base_StringView base_sv_chop_by(base_StringView *string_view, char delimiter);
void base_sv_print(base_StringView string_view);

// #ifdef BASE_STRING_IMPLEMENTATION
base_StringView base_sv_from_cstr(char *string)
{
    return (base_StringView){
        .data = string,
        .size = strlen(string)};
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

void base_sv_print(base_StringView string_view)
{
    printf("%.*s", (int)string_view.size, string_view.data);
}
// #endif

#endif
