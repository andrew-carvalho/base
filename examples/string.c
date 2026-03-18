#include <stdio.h>

#define BASE_STRING_IMPLEMENTATION
#include "../src/base_string.h"

int main(int argc, char *argv[])
{
    base_StringView sv = base_sv_from_cstr("Andrew Ignacio");
    base_StringView ex = base_sv_chop_by(&sv, ' ');

    base_sv_print(sv);
    printf("\n");
    base_sv_print(ex);
    printf("\n");
    return 0;
}
