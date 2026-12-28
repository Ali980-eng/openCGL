#include "cformat/test.h"
#include "cgen/ddt/stack.h"

TEST_MAIN(cgen_stack);

    cstack stack;
    cstack_init(&stack);
    TEST_EQU(cstack_size(&stack), (size_t)0);
    TEST_EQU(cstack_capacity(&stack), (size_t)4);

    cstack_push(&stack, cdynamic_int(10));
    cstack_push(&stack, cdynamic_int(20));
    cstack_push(&stack, cdynamic_int(30));
    cstack_push(&stack, cdynamic_int(40));
    cstack_push(&stack, cdynamic_int(50));
    TEST_EQU(cstack_size(&stack), (size_t)5);
    TEST_EQU(cstack_capacity(&stack), (size_t)8);
    TEST_EQU(cstack_peek(&stack).value, 50.0);

    TEST_EQU(cstack_pop(&stack).value, 50.0);
    TEST_EQU(cstack_size(&stack), (size_t)4);
    TEST_EQU(cstack_peek(&stack).value, 40.0);
    TEST_EQU(cstack_pop(&stack).value, 40.0);
    TEST_EQU(cstack_pop(&stack).value, 30.0);
    TEST_EQU(cstack_pop(&stack).value, 20.0);
    TEST_EQU(cstack_pop(&stack).value, 10.0);
    TEST_EQU(cstack_size(&stack), (size_t)0);
    TEST_EQU(cstack_pop(&stack).id, dyn_enum_null);
    cstack_free(&stack);
    TEST_EQU(stack.data == NULL, true);

TEST_EXIT(true)