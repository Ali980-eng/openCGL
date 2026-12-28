#include "cformat/test.h"
#include "cgen/ddt/dynamic.h"
#include <math.h>

TEST_MAIN(cgen_dynamic);

    cdynamic empty = cdynamic_new();
    TEST_EQU(cdynamic_is_null(empty), true);
    TEST_EQU(cdynamic_get_value(empty), 0.0);
    TEST_EQU(strcmp(cdynamic_type_name(empty), "NULL"), 0);

    cdynamic flag = cdynamic_bool(true);
    TEST_EQU(cdynamic_is_bool(flag), true);
    TEST_EQU(cdynamic_get_bool(flag), true);
    TEST_EQU(cdynamic_get_int(flag), 1);

    cdynamic letter = cdynamic_char('A');
    TEST_EQU(cdynamic_is_char(letter), true);
    TEST_EQU(cdynamic_get_char(letter), 'A');

    cdynamic integer = cdynamic_int(42);
    TEST_EQU(strcmp(cdynamic_type_name(integer), "INT"), 0);
    TEST_EQU(cdynamic_get_int(integer), 42);
    TEST_EQU(cdynamic_get_double(integer), 42.0);

    cdynamic large_integer = cdynamic_long(123456L);
    TEST_EQU(cdynamic_is_long(large_integer), true);
    TEST_EQU(strcmp(cdynamic_type_name(large_integer), "LONG"), 0);
    TEST_EQU(cdynamic_get_long(large_integer), 123456L);
    TEST_EQU(cdynamic_get_int(large_integer), 123456);
    TEST_EQU(cdynamic_is_long(cdynamic_cast2long(integer)), true);

    cdynamic decimal = cdynamic_float(3.5f);
    TEST_EQU(cdynamic_is_float(decimal), true);
    TEST_EQU(cdynamic_get_float(decimal), 3.5f);
    TEST_EQU(cdynamic_get_double(cdynamic_double(2.25)), 2.25);

    cdynamic converted = cdynamic_convert_to(integer, dyn_enum_double);
    TEST_EQU(cdynamic_is_double(converted), true);
    TEST_EQU(cdynamic_get_value(converted), 42.0);
    converted = cdynamic_convert_to(integer, dyn_enum_long);
    TEST_EQU(cdynamic_is_long(converted), true);
    TEST_EQU(cdynamic_get_long(converted), 42L);
    TEST_EQU(cdynamic_is_int(cdynamic_copy(integer)), true);

    cdynamic initialized;
    cdynamic_self(&initialized);
    TEST_EQU(cdynamic_is_null(initialized), true);
    TEST_EQU(cdynamic_get_int(initialized), 0);
    TEST_EQU(cdynamic_get_long(initialized), 0L);
    TEST_EQU(cdynamic_get_double(initialized), 0.0);

    cdynamic out_of_range = cdynamic_double(1.0e100);
    TEST_EQU(cdynamic_get_short(out_of_range), (short)0);
    TEST_EQU(cdynamic_get_int(out_of_range), 0);
    TEST_EQU(cdynamic_get_long(out_of_range), 0L);
    TEST_EQU(cdynamic_is_null(cdynamic_cast2long(out_of_range)), true);

    cdynamic not_a_number = cdynamic_double(NAN);
    TEST_EQU(cdynamic_get_int(not_a_number), 0);
    TEST_EQU(cdynamic_is_null(cdynamic_cast2int(not_a_number)), true);
    TEST_EQU(cdynamic_is_null(cdynamic_convert_to(integer, 255)), true);

TEST_EXIT(true)