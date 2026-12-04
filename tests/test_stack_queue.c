#include "cstl_test.h"
#include <cstl/cstl.h>

static void stack_lifo_and_bounds(void)
{
    c_stack st;
    CHECK_EQ(stack_init(&st, 3, TYPE_INT), CSTL_SUCCESS);
    CHECK(stack_top(&st) == NULL);
    for(int i = 0; i < 3; i++) CHECK_EQ(stack_push(&st, &i, TYPE_INT), CSTL_SUCCESS);
    int x = 9;
    CHECK_EQ(stack_push(&st, &x, TYPE_INT), CSTL_ERROR_FULL);
    CHECK_EQ(*(int*)stack_top(&st), 2);
    CHECK_EQ(stack_size(&st), 3);
    stack_free(&st);
}

//Problem 2: popped values must be copied out, not left in the buffer.
static void stack_pop_copies_value_out(void)
{
    c_stack st;
    stack_init(&st, 2, TYPE_INT);
    int a = 1, b = 2, out = 0;
    stack_push(&st, &a, TYPE_INT);
    CHECK_EQ(stack_pop(&st, &out), CSTL_SUCCESS);
    stack_push(&st, &b, TYPE_INT);
    CHECK_EQ(out, 1);
    CHECK_EQ(stack_pop(&st, NULL), CSTL_SUCCESS);
    CHECK_EQ(stack_pop(&st, &out), CSTL_ERROR_EMPTY);
    stack_free(&st);
}

static void queue_fifo_wraps_around(void)
{
    c_queue q;
    CHECK_EQ(queue_init(&q, 3, TYPE_INT), CSTL_SUCCESS);
    int out = -1;
    for(int round = 0; round < 5; round++)
    {
        for(int i = 0; i < 3; i++) { int v = round * 10 + i; CHECK_EQ(queue_push(&q, &v, TYPE_INT), CSTL_SUCCESS); }
        CHECK_EQ(queue_push(&q, &out, TYPE_INT), CSTL_ERROR_FULL);
        for(int i = 0; i < 3; i++) { CHECK_EQ(queue_pop(&q, &out), CSTL_SUCCESS); CHECK_EQ(out, round * 10 + i); }
    }
    CHECK_EQ(queue_pop(&q, &out), CSTL_ERROR_EMPTY);
    queue_free(&q);
}

//Problem 2: popped values must survive the next push into the same slot.
static void queue_pop_copies_value_out(void)
{
    c_queue q;
    queue_init(&q, 1, TYPE_INT);
    int a = 1, b = 2, out = 0;
    queue_push(&q, &a, TYPE_INT);
    queue_pop(&q, &out);
    queue_push(&q, &b, TYPE_INT);
    CHECK_EQ(out, 1);
    queue_free(&q);
}

//Problem 6: consistent status codes.
static void status_codes(void)
{
    c_stack st;
    c_queue q;
    double d = 1.0;
    CHECK_EQ(stack_init(NULL, 1, TYPE_INT), CSTL_ERROR_NULL_PTR);
    CHECK_EQ(queue_init(NULL, 1, TYPE_INT), CSTL_ERROR_NULL_PTR);
    test_alloc_fail_after(0);
    CHECK_EQ(stack_init(&st, 1, TYPE_INT), CSTL_INIT_FAILED);
    test_alloc_fail_after(0);
    CHECK_EQ(queue_init(&q, 1, TYPE_INT), CSTL_INIT_FAILED);
    test_alloc_fail_after(-1);
    stack_free(&st);
    queue_free(&q);

    stack_init(&st, 1, TYPE_INT);
    queue_init(&q, 1, TYPE_INT);
    CHECK_EQ(stack_push(&st, &d, TYPE_DOUBLE), CSTL_ERROR_TYPE_MISMATCH);
    CHECK_EQ(queue_push(&q, &d, TYPE_DOUBLE), CSTL_ERROR_TYPE_MISMATCH);
    stack_free(&st);
    queue_free(&q);
}

int main(void)
{
    RUN_TEST(stack_lifo_and_bounds);
    RUN_TEST(stack_pop_copies_value_out);
    RUN_TEST(queue_fifo_wraps_around);
    RUN_TEST(queue_pop_copies_value_out);
    RUN_TEST(status_codes);
    return TEST_REPORT();
}
