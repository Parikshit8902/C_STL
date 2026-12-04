#include "cstl_test.h"
#include <cstl/cstl.h>

static void build_and_modify(void)
{
    c_string s = C_STRING_INIT;
    c_string t = C_STRING_INIT;
    CHECK_EQ(string_init("Hello", &s), CSTL_SUCCESS);
    CHECK_EQ(string_size(&s), 5);
    CHECK_EQ(string_add(&s, '!'), CSTL_SUCCESS);
    CHECK_EQ(string_set(&s, 'J', 0), CSTL_SUCCESS);
    CHECK(strcmp(s.str, "Jello!") == 0);
    CHECK_EQ(string_set(&s, 'x', 6), CSTL_INDEX_OOB);
    string_init(" there", &t);
    CHECK_EQ(string_concat(&s, &t), CSTL_SUCCESS);
    CHECK(strcmp(s.str, "Jello! there") == 0);
    CHECK_EQ(string_size(&s), 12);
    CHECK_EQ(string_init("again", &s), CSTL_SUCCESS); //Re-init frees the old buffer.
    CHECK(strcmp(s.str, "again") == 0);
    string_free(&s);
    string_free(&t);
}

static void concat_with_itself(void)
{
    c_string s = C_STRING_INIT;
    string_init("ab", &s);
    CHECK_EQ(string_concat(&s, &s), CSTL_SUCCESS);
    CHECK(strcmp(s.str, "abab") == 0);
    string_free(&s);
}

//Problem 6: consistent status codes for uninitialised strings.
static void status_codes(void)
{
    c_string s = C_STRING_INIT;
    CHECK_EQ(string_add(&s, 'x'), CSTL_ERROR_NULL_PTR);
    CHECK_EQ(string_set(&s, 'x', 0), CSTL_ERROR_NULL_PTR);
    CHECK_EQ(string_concat(&s, &s), CSTL_ERROR_NULL_PTR);
    CHECK_EQ(string_print(&s), CSTL_ERROR_NULL_PTR);
    CHECK_EQ(string_init(NULL, &s), CSTL_ERROR_NULL_PTR);
    string_init("keep", &s);
    test_alloc_fail_after(0);
    CHECK_EQ(string_init("lost", &s), CSTL_INIT_FAILED);
    test_alloc_fail_after(-1);
    CHECK(strcmp(s.str, "keep") == 0);
    string_free(&s);
}

//Problem 7: messages come from cstl_strerror instead of the library printing.
static void strerror_messages(void)
{
    CHECK(strcmp(cstl_strerror(CSTL_SUCCESS), "Success.") == 0);
    CHECK(strcmp(cstl_strerror(CSTL_INDEX_OOB), "Index out of bound.") == 0);
    CHECK(strcmp(cstl_strerror(12345), "Unknown Error.") == 0);
}

int main(void)
{
    RUN_TEST(build_and_modify);
    RUN_TEST(concat_with_itself);
    RUN_TEST(status_codes);
    RUN_TEST(strerror_messages);
    return TEST_REPORT();
}
