#include "cformat/test.h"
#include "cgen/ddt/array.h"

TEST_MAIN(cgen_array);

    carray values;
    carray_init(&values);
    TEST_EQU(values.size, (size_t)0);
    TEST_EQU(values.capacity, (size_t)4);

    cdynamic one = cdynamic_int(10);
    cdynamic two = cdynamic_int(20);
    cdynamic three = cdynamic_int(30);
    carray_append(&values, one);
    carray_append(&values, three);
    carray_insert(&values, 1, two);
    TEST_EQU(carray_size(&values), (size_t)3);
    TEST_EQU(carray_at(&values, 0).value, 10.0);
    TEST_EQU(carray_get(&values, 1), 20.0);
    TEST_EQU(carray_find(&values, three), (size_t)2);
    TEST_EQU(carray_contains(&values, two), true);
    TEST_EQU(carray_count(&values, two), (size_t)1);
    TEST_EQU(carray_last_index(&values), (size_t)2);
    TEST_EQU(carray_last_element(&values).value, 30.0);

    carray copy;
    carray_set(&copy, &values);
    TEST_EQU(carray_size(&copy), carray_size(&values));
    TEST_EQU(carray_at(&copy, 1).value, 20.0);

    carray_remove_at(&values, 1);
    TEST_EQU(carray_size(&values), (size_t)2);
    TEST_EQU(carray_at(&values, 1).value, 30.0);
    carray_remove_at(&values, 99);
    TEST_EQU(carray_size(&values), (size_t)2);

    carray_clear(&values);
    TEST_EQU(carray_size(&values), (size_t)0);
    TEST_EQU(carray_capacity(&values), (size_t)4);
    carray_free(&copy);
    carray_free(&values);
    TEST_EQU(values.data == NULL, true);

TEST_EXIT(true)