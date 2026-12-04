#include "cstl_test.h"
#include <cstl/cstl.h>

static void push_get_and_grow(void)
{
    c_vector v;
    CHECK_EQ(vector_init(&v, 2, TYPE_INT), CSTL_SUCCESS);
    for(int i = 0; i < 100; i++) CHECK_EQ(vector_push_back(&v, &i, TYPE_INT), CSTL_SUCCESS);
    CHECK_EQ(vector_size(&v), 100);
    for(int i = 0; i < 100; i++) CHECK_EQ(*(int*)vector_get(&v, (size_t)i), i);
    CHECK(vector_get(&v, 100) == NULL);
    vector_free(&v);
    CHECK_EQ(vector_size(&v), 0);
}

//Problem 2: the popped value used to be a pointer into the buffer, overwritten by the next push.
static void pop_copies_value_out(void)
{
    c_vector v;
    vector_init(&v, 4, TYPE_INT);
    int a = 1, b = 2, out = 0;
    vector_push_back(&v, &a, TYPE_INT);
    CHECK_EQ(vector_pop_back(&v, &out), CSTL_SUCCESS);
    vector_push_back(&v, &b, TYPE_INT);
    CHECK_EQ(out, 1);
    CHECK_EQ(vector_pop_back(&v, NULL), CSTL_SUCCESS); //Discarding is allowed.
    CHECK_EQ(vector_pop_back(&v, &out), CSTL_ERROR_EMPTY);
    vector_free(&v);
}

//Problem 6: the vector used to return -1 instead of status codes.
static void returns_status_codes(void)
{
    c_vector v;
    int x = 1;
    double d = 1.0;
    CHECK_EQ(vector_init(NULL, 1, TYPE_INT), CSTL_ERROR_NULL_PTR);
    CHECK_EQ(vector_init(&v, 1, (datatype)99), CSTL_ERROR_TYPE_MISMATCH);
    CHECK_EQ(vector_init(&v, 1, TYPE_INT), CSTL_SUCCESS);
    CHECK_EQ(vector_push_back(&v, &d, TYPE_DOUBLE), CSTL_ERROR_TYPE_MISMATCH);
    CHECK_EQ(vector_push_back(&v, NULL, TYPE_INT), CSTL_ERROR_NULL_PTR);
    CHECK_EQ(vector_push_back(NULL, &x, TYPE_INT), CSTL_ERROR_NULL_PTR);
    CHECK_EQ(vector_pop_back(NULL, &x), CSTL_ERROR_NULL_PTR);
    vector_free(&v);
}

static void allocation_failures_leave_vector_usable(void)
{
    c_vector v;
    int x = 7;
    test_alloc_fail_after(0);
    CHECK_EQ(vector_init(&v, 1, TYPE_INT), CSTL_INIT_FAILED);
    vector_free(&v); //Must be safe after a failed init.

    test_alloc_fail_after(-1);
    vector_init(&v, 1, TYPE_INT);
    vector_push_back(&v, &x, TYPE_INT);
    test_alloc_fail_after(0); //The growth realloc fails.
    CHECK_EQ(vector_push_back(&v, &x, TYPE_INT), CSTL_ERROR_ALLOC_FAIL);
    test_alloc_fail_after(-1);
    CHECK_EQ(vector_size(&v), 1);
    CHECK_EQ(*(int*)vector_get(&v, 0), 7);
    vector_free(&v);
}

int main(void)
{
    RUN_TEST(push_get_and_grow);
    RUN_TEST(pop_copies_value_out);
    RUN_TEST(returns_status_codes);
    RUN_TEST(allocation_failures_leave_vector_usable);
    return TEST_REPORT();
}
