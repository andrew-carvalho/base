#include <stdio.h>
#include <stdlib.h>

#define BASE_STRING_IMPLEMENTATION
#include "../src/base_string.h"

int main(int argc, char *argv[])
{
    printf("-----------------------------------------------------\n");
    base_StringView example1 = base_sv_from_cstr("Andrew|Ignacio");
    base_StringView example2 = base_sv_chop_by(&example1, '|');
    base_sv_println(example1);
    base_sv_println(example2);

    printf("-----------------------------------------------------\n");
    base_StringView example3 = base_sv_from_cstr("Andrew Ignacio");
    base_StringView example4 = base_sv_chop_by_space(&example3);
    base_sv_println(example3);
    base_sv_println(example4);

    printf("-----------------------------------------------------\n");
    base_StringView example5 = base_sv_from_cstr("zzzzexemploaaaaa");
    base_sv_println(example5);
    base_sv_trim_left_char(&example5, 'z');
    base_sv_println(example5);
    base_sv_trim_right_char(&example5, 'a');
    base_sv_println(example5);

    printf("-----------------------------------------------------\n");
    base_StringView example6 = base_sv_from_cstr("   exemplo  ");
    printf("|");
    base_sv_print(example6);
    printf("|\n");
    base_sv_trim_spaces(&example6);
    printf("|");
    base_sv_print(example6);
    printf("|\n");

    printf("-----------------------------------------------------\n");
    base_StringView example7 = base_sv_from_cstr("Andrew Ignacio");
    char *example8 = base_sv_to_cstr(example7);
    printf("%s\n", example8);
    free(example8);

    printf("-----------------------------------------------------\n");
    base_StringView example9 = base_sv_from_cstr("Andrew");
    base_StringView example10 = base_sv_from_cstr("Andrew");
    if (base_sv_compare(example9, example10))
    {
        base_sv_print(example9);
        printf(" == ");
        base_sv_println(example10);
    }

    printf("-----------------------------------------------------\n");
    base_StringView example11 = base_sv_from_cstr("16543");
    int number = base_sv_to_int(example11);
    printf("%d\n", number);

    printf("-----------------------------------------------------\n");
    base_StringView example12 = base_sv_from_file("string.txt");
    base_sv_println(example12);
    base_StringView example13 = base_sv_chop_by_line(&example12);
    printf("primeira linha do arquivo: ");
    base_sv_println(example13);
    free(example13.data);

    printf("-----------------------------------------------------\n");
    base_StringView example14 = base_sv_from_cstr("Andrew ");
    base_StringView example15 = base_sv_from_cstr("Ignacio");
    base_StringView example16 = base_sv_append(example14, example15);
    base_sv_println(example16);

    printf("-----------------------------------------------------\n");
    base_StringView example17 = base_sv_from_cstr("Andrew ");
    base_StringView example18 = base_sv_from_cstr("Ignacio");
    base_StringBuilder builder_example1 = base_sb_create(example17.size + example18.size);
    base_sb_append_sv(&builder_example1, example17);
    base_sb_append_sv(&builder_example1, example18);
    printf("%s\n", base_sb_to_cstr(&builder_example1));
    base_sb_destroy(&builder_example1);

    return 0;
}
