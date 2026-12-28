#include "cformat/test.h"
#include "cgen/ddt/queue.h"

TEST_MAIN(cgen_queue);

    cqueue queue;
    cqueue_init(&queue);
    TEST_EQU(cqueue_size(&queue), (size_t)0);
    TEST_EQU(cqueue_capacity(&queue), (size_t)4);

    cqueue_enqueue(&queue, cdynamic_int(1));
    cqueue_enqueue(&queue, cdynamic_int(2));
    cqueue_enqueue(&queue, cdynamic_int(3));
    cqueue_enqueue(&queue, cdynamic_int(4));
    cqueue_enqueue(&queue, cdynamic_int(5));
    TEST_EQU(cqueue_size(&queue), (size_t)5);
    TEST_EQU(cqueue_capacity(&queue), (size_t)8);
    TEST_EQU(queue.data[0].value, 1.0);

    cqueue_dequeue(&queue);
    TEST_EQU(cqueue_size(&queue), (size_t)4);
    TEST_EQU(queue.data[0].value, 2.0);
    cqueue_dequeue(&queue);
    TEST_EQU(queue.data[0].value, 3.0);

    cqueue copy;
    cqueue_set(&copy, &queue);
    TEST_EQU(cqueue_size(&copy), cqueue_size(&queue));
    TEST_EQU(copy.data[0].value, 3.0);

    while (cqueue_size(&queue) > 0) cqueue_dequeue(&queue);
    cqueue_dequeue(&queue);
    TEST_EQU(cqueue_size(&queue), (size_t)0);
    cqueue_free(&copy);
    cqueue_free(&queue);
    TEST_EQU(queue.data == NULL, true);

TEST_EXIT(true)