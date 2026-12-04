#ifndef CSTL_TEST_H
#define CSTL_TEST_H

//Minimal single-header test runner for C_STL, plus a counting allocator.
//Include this BEFORE cstl.h: it routes the library's allocations through test_malloc & co., which
//  - count live allocations, so every test can assert that nothing leaked, and
//  - can be told to fail the Nth allocation, so error paths can be exercised.

#include <stdio.h>
#include <stdlib.h>

static long test_alloc_live = 0;     //Allocations not yet freed.
static long test_alloc_calls = 0;    //Allocation attempts since the last test_alloc_fail_after().
static long test_alloc_fail_at = -1; //Index of the attempt that should fail, or -1 for never.

static int test_alloc_should_fail(void)
{
    long call = test_alloc_calls++;
    return test_alloc_fail_at >= 0 && call == test_alloc_fail_at;
}

static void* test_malloc(size_t size)
{
    if(test_alloc_should_fail()) return NULL;
    void* p = malloc(size);
    if(p) test_alloc_live++;
    return p;
}

static void* test_calloc(size_t count, size_t size)
{
    if(test_alloc_should_fail()) return NULL;
    void* p = calloc(count, size);
    if(p) test_alloc_live++;
    return p;
}

static void* test_realloc(void* ptr, size_t size)
{
    if(test_alloc_should_fail()) return NULL;
    void* p = realloc(ptr, size);
    if(p && !ptr) test_alloc_live++;
    return p;
}

static void test_free(void* ptr)
{
    if(ptr) test_alloc_live--;
    free(ptr);
}

//Make the Nth allocation attempt from now (0-based) fail. Pass -1 to stop failing.
static void test_alloc_fail_after(long n)
{
    test_alloc_calls = 0;
    test_alloc_fail_at = n;
}

#define CSTL_MALLOC(size) test_malloc(size)
#define CSTL_CALLOC(count, size) test_calloc((count), (size))
#define CSTL_REALLOC(ptr, size) test_realloc((ptr), (size))
#define CSTL_FREE(ptr) test_free(ptr)

static int test_checks = 0;
static int test_failures = 0;

#define CHECK(cond) do { \
    test_checks++; \
    if(!(cond)) { test_failures++; fprintf(stderr, "  FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); } \
} while(0)

#define CHECK_EQ(actual, expected) do { \
    long long cstl_test_a = (long long)(actual), cstl_test_e = (long long)(expected); \
    test_checks++; \
    if(cstl_test_a != cstl_test_e) { test_failures++; \
        fprintf(stderr, "  FAIL %s:%d: %s == %lld, expected %s == %lld\n", __FILE__, __LINE__, #actual, cstl_test_a, #expected, cstl_test_e); } \
} while(0)

//Runs one test and checks it left no allocation behind.
#define RUN_TEST(fn) do { \
    long cstl_test_live_before = test_alloc_live; \
    test_alloc_fail_after(-1); \
    printf("%s\n", #fn); \
    fn(); \
    test_alloc_fail_after(-1); \
    test_checks++; \
    if(test_alloc_live != cstl_test_live_before) { test_failures++; \
        fprintf(stderr, "  FAIL %s leaked %ld allocation(s)\n", #fn, test_alloc_live - cstl_test_live_before); } \
} while(0)

#define TEST_REPORT() ( \
    printf("%d checks, %d failures\n", test_checks, test_failures), \
    (test_failures == 0) ? 0 : 1)

#endif
