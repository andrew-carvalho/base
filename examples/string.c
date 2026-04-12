#include <stdio.h>
#include <stdlib.h>

#define BASE_STRING_IMPLEMENTATION
#include "../src/base_string.h"

int main(int argc, char *argv[])
{
    printf("-----------------------------------------------------\n");
    base_StringView sv = base_sv_from_cstr("Andrew|Ignacio");
    base_StringView ex = base_sv_chop_by(&sv, '|');
    base_sv_println(sv);
    base_sv_println(ex);

    printf("-----------------------------------------------------\n");
    base_StringView name = base_sv_from_cstr("Andrew Ignacio");
    base_StringView first_name = base_sv_chop_by_space(&name);
    base_sv_println(name);
    base_sv_println(first_name);

    printf("-----------------------------------------------------\n");
    base_StringView aa = base_sv_from_cstr("zzzzexemploaaaaa");
    base_sv_println(aa);
    base_sv_trim_left_char(&aa, 'z');
    base_sv_println(aa);
    base_sv_trim_right_char(&aa, 'a');
    base_sv_println(aa);

    printf("-----------------------------------------------------\n");
    base_StringView bb = base_sv_from_cstr("   exemplo  ");
    printf("|");
    base_sv_print(bb);
    printf("|\n");
    base_sv_trim_spaces(&bb);
    printf("|");
    base_sv_print(bb);
    printf("|\n");

    printf("-----------------------------------------------------\n");
    base_StringView cc = base_sv_from_cstr("Andrew Ignacio");
    char *full_name = base_sv_to_cstr(cc);
    printf("%s\n", full_name);
    free(full_name);

    printf("-----------------------------------------------------\n");
    base_StringView dd = base_sv_from_cstr("Andrew");
    base_StringView ee = base_sv_from_cstr("Andrew");
    if (base_sv_compare(dd, ee))
    {
        base_sv_print(dd);
        printf(" == ");
        base_sv_println(ee);
    }

    printf("-----------------------------------------------------\n");
    base_StringView ff = base_sv_from_cstr("16543");
    int number = base_sv_to_int(ff);
    printf("%d\n", number);

    printf("-----------------------------------------------------\n");
    base_StringView gg = base_sv_from_file("string.txt");
    base_sv_println(gg);
    base_StringView hh = base_sv_chop_by_line(&gg);
    printf("primeira linha do arquivo: ");
    base_sv_println(hh);
    free(hh.data);

    printf("-----------------------------------------------------\n");
    base_StringView base_name = base_sv_from_cstr("Andrew ");
    base_StringView sure_name = base_sv_from_cstr("Ignacio");
    base_StringView literal_name = base_sv_append(base_name, sure_name);
    base_sv_println(literal_name);

    return 0;
}
