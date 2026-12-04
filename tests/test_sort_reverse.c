#include "cstl_test.h"
#include <cstl/cstl.h>
#include <time.h>

static int is_sorted_int(const int* a, size_t n, int flg)
{
    for(size_t i = 1; i < n; i++)
    {
        if(flg == CSTL_ASC ? a[i - 1] > a[i] : a[i - 1] < a[i]) return 0;
    }
    return 1;
}

static void sorts_ascending_and_descending(void)
{
    int a[] = {10, 12, 3, 2, 1, 14, 4, 6, 11, 19, 15, 3, -5};
    size_t n = sizeof a / sizeof a[0];
    CHECK_EQ(c_sort(a, 0, n - 1, n, CSTL_ASC, TYPE_INT), CSTL_SUCCESS);
    CHECK(is_sorted_int(a, n, CSTL_ASC));
    CHECK_EQ(c_sort(a, 0, n - 1, n, CSTL_DESC, TYPE_INT), CSTL_SUCCESS);
    CHECK(is_sorted_int(a, n, CSTL_DESC));

    double d[] = {2.5, -1.0, 3.25, 0.0};
    CHECK_EQ(c_sort(d, 0, 3, 4, CSTL_ASC, TYPE_DOUBLE), CSTL_SUCCESS);
    CHECK(d[0] == -1.0 && d[1] == 0.0 && d[2] == 2.5 && d[3] == 3.25);
}

static void sorts_a_subrange_only(void)
{
    int a[] = {9, 5, 4, 3, 0};
    CHECK_EQ(c_sort(a, 1, 3, 5, CSTL_ASC, TYPE_INT), CSTL_SUCCESS);
    CHECK(a[0] == 9 && a[1] == 3 && a[2] == 4 && a[3] == 5 && a[4] == 0);
}

//Problem 5: a last-element pivot made sorted / equal input quadratic (20k sorted ints took ~5s).
static void adversarial_inputs_are_fast(void)
{
    size_t n = 200000;
    int* a = (int*)malloc(n * sizeof(int));
    clock_t start = clock();
    for(size_t i = 0; i < n; i++) a[i] = (int)i;
    CHECK_EQ(c_sort(a, 0, n - 1, n, CSTL_ASC, TYPE_INT), CSTL_SUCCESS);
    CHECK(is_sorted_int(a, n, CSTL_ASC));
    CHECK_EQ(c_sort(a, 0, n - 1, n, CSTL_DESC, TYPE_INT), CSTL_SUCCESS); //Reverse of sorted.
    CHECK(is_sorted_int(a, n, CSTL_DESC));
    for(size_t i = 0; i < n; i++) a[i] = 7;
    CHECK_EQ(c_sort(a, 0, n - 1, n, CSTL_ASC, TYPE_INT), CSTL_SUCCESS);
    for(size_t i = 0; i < n; i++) a[i] = (int)((i * 2654435761u) % 1000);
    CHECK_EQ(c_sort(a, 0, n - 1, n, CSTL_ASC, TYPE_INT), CSTL_SUCCESS);
    CHECK(is_sorted_int(a, n, CSTL_ASC));
    double seconds = (double)(clock() - start) / CLOCKS_PER_SEC;
    CHECK(seconds < 2.0);
    free(a);
}

//Problem 5: sorting pointers used to silently do nothing and report success.
static void rejects_void_ptr_and_bad_arguments(void)
{
    void* p[3] = {NULL, NULL, NULL};
    int a[3] = {3, 2, 1};
    CHECK_EQ(c_sort(p, 0, 2, 3, CSTL_ASC, TYPE_VOID_PTR), CSTL_ERROR_TYPE_MISMATCH);
    CHECK_EQ(c_sort(NULL, 0, 2, 3, CSTL_ASC, TYPE_INT), CSTL_ERROR_NULL_PTR);
    CHECK_EQ(c_sort(a, 0, 3, 3, CSTL_ASC, TYPE_INT), CSTL_INDEX_OOB);
    test_alloc_fail_after(0);
    CHECK_EQ(c_sort(a, 0, 2, 3, CSTL_ASC, TYPE_INT), CSTL_ERROR_ALLOC_FAIL);
}

static void reverse_works(void)
{
    int a[] = {1, 2, 3, 4, 5};
    CHECK_EQ(c_reverse(a, 0, 4, 5, TYPE_INT), CSTL_SUCCESS);
    CHECK(a[0] == 5 && a[1] == 4 && a[2] == 3 && a[3] == 2 && a[4] == 1);
    CHECK_EQ(c_reverse(a, 1, 3, 5, TYPE_INT), CSTL_SUCCESS);
    CHECK(a[0] == 5 && a[1] == 2 && a[2] == 3 && a[3] == 4 && a[4] == 1);
    CHECK_EQ(c_reverse(a, 0, 5, 5, TYPE_INT), CSTL_INDEX_OOB);
}

int main(void)
{
    RUN_TEST(sorts_ascending_and_descending);
    RUN_TEST(sorts_a_subrange_only);
    RUN_TEST(adversarial_inputs_are_fast);
    RUN_TEST(rejects_void_ptr_and_bad_arguments);
    RUN_TEST(reverse_works);
    return TEST_REPORT();
}
