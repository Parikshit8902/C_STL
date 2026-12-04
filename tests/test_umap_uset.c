#include "cstl_test.h"
#include <cstl/cstl.h>

static void umap_insert_get_update_remove(void)
{
    c_umap m;
    CHECK_EQ(umap_init(&m, 4, TYPE_INT, TYPE_FLOAT), CSTL_SUCCESS);
    for(int i = 0; i < 100; i++) { float v = i * 1.5f; CHECK_EQ(umap_insert(&m, &i, &v), CSTL_SUCCESS); }
    CHECK_EQ(umap_size(&m), 100);
    for(int i = 0; i < 100; i++) { float* v = (float*)umap_get(&m, &i); CHECK(v && *v == i * 1.5f); }
    int k = 3; float nv = 99.0f;
    CHECK_EQ(umap_insert(&m, &k, &nv), CSTL_SUCCESS);
    CHECK_EQ(umap_size(&m), 100);
    CHECK(*(float*)umap_get(&m, &k) == 99.0f);
    CHECK_EQ(umap_remove(&m, &k), CSTL_SUCCESS);
    CHECK(umap_get(&m, &k) == NULL);
    CHECK_EQ(umap_remove(&m, &k), CSTL_ERROR_NOT_FOUND);
    k = 4;
    CHECK(*(float*)umap_get(&m, &k) == 6.0f); //Still reachable past the tombstone.
    umap_free(&m);
}

//Problem 1: insert/remove churn filled every bucket with tombstones and insert then looped forever.
static void umap_churn_terminates(void)
{
    c_umap m;
    umap_init(&m, 16, TYPE_INT, TYPE_INT);
    for(int i = 0; i < 10000; i++)
    {
        CHECK_EQ(umap_insert(&m, &i, &i), CSTL_SUCCESS);
        CHECK_EQ(umap_remove(&m, &i), CSTL_SUCCESS);
    }
    CHECK_EQ(umap_size(&m), 0);
    CHECK(m.capacity <= 64); //Tombstones are cleared without unbounded growth.
    int missing = -1;
    CHECK(umap_get(&m, &missing) == NULL);
    umap_free(&m);
}

//Problem 3: if the value allocation failed, the key copy leaked and the bucket was half-filled.
static void umap_failed_insert_leaves_map_unchanged(void)
{
    c_umap m;
    umap_init(&m, 16, TYPE_INT, TYPE_INT);
    int k = 1, v = 10;
    long live = test_alloc_live;
    test_alloc_fail_after(1); //Key copy succeeds, value copy fails.
    CHECK_EQ(umap_insert(&m, &k, &v), CSTL_ERROR_ALLOC_FAIL);
    test_alloc_fail_after(0); //Key copy fails.
    CHECK_EQ(umap_insert(&m, &k, &v), CSTL_ERROR_ALLOC_FAIL);
    test_alloc_fail_after(-1);
    CHECK_EQ(test_alloc_live, live);
    CHECK_EQ(umap_size(&m), 0);
    CHECK(umap_get(&m, &k) == NULL);
    CHECK_EQ(umap_insert(&m, &k, &v), CSTL_SUCCESS);
    CHECK_EQ(*(int*)umap_get(&m, &k), 10);
    umap_free(&m);
}

//Problem 6: a failed resize must report ALLOC_FAIL and leave the map intact.
static void umap_failed_resize(void)
{
    c_umap m;
    umap_init(&m, 2, TYPE_INT, TYPE_INT);
    int k = 1;
    umap_insert(&m, &k, &k);
    k = 2;
    test_alloc_fail_after(0); //The resize calloc fails.
    CHECK_EQ(umap_insert(&m, &k, &k), CSTL_ERROR_ALLOC_FAIL);
    test_alloc_fail_after(-1);
    k = 1;
    CHECK_EQ(*(int*)umap_get(&m, &k), 1);
    CHECK_EQ(umap_init(NULL, 1, TYPE_INT, TYPE_INT), CSTL_ERROR_NULL_PTR);
    CHECK_EQ(umap_resize(NULL), CSTL_ERROR_NULL_PTR);
    umap_free(&m);
}

static void uset_insert_find_remove(void)
{
    c_uset s;
    CHECK_EQ(uset_init(&s, 8, TYPE_CHAR), CSTL_SUCCESS);
    char letters[] = {'A', 'B', 'C', 'A', 'D', 'B'};
    for(int i = 0; i < 6; i++) CHECK_EQ(uset_insert(&s, &letters[i]), CSTL_SUCCESS);
    CHECK_EQ(uset_size(&s), 4);
    char x = 'X', b = 'B', d = 'D';
    CHECK(!uset_find(&s, &x));
    CHECK_EQ(uset_remove(&s, &b), CSTL_SUCCESS);
    CHECK(!uset_find(&s, &b));
    CHECK(uset_find(&s, &d));
    CHECK_EQ(uset_remove(&s, &b), CSTL_ERROR_NOT_FOUND);
    uset_free(&s);
}

//Problem 1 (set variant): with every bucket full of tombstones, insert overwrote a random slot.
static void uset_churn_terminates(void)
{
    c_uset s;
    uset_init(&s, 16, TYPE_INT);
    for(int i = 0; i < 10000; i++)
    {
        CHECK_EQ(uset_insert(&s, &i), CSTL_SUCCESS);
        CHECK_EQ(uset_remove(&s, &i), CSTL_SUCCESS);
    }
    for(int i = 0; i < 50; i++) uset_insert(&s, &i);
    CHECK_EQ(uset_size(&s), 50);
    for(int i = 0; i < 50; i++) CHECK(uset_find(&s, &i));
    uset_free(&s);
}

//Problem 6: uset_resize used to report NOT_FOUND on allocation failure.
static void uset_failed_resize(void)
{
    c_uset s;
    uset_init(&s, 2, TYPE_INT);
    int k = 1;
    uset_insert(&s, &k);
    k = 2;
    test_alloc_fail_after(0);
    CHECK_EQ(uset_insert(&s, &k), CSTL_ERROR_ALLOC_FAIL);
    test_alloc_fail_after(-1);
    CHECK_EQ(uset_size(&s), 1);
    uset_free(&s);
}

//Problem 4: there is no iteration API yet, so callers walk every bucket up to capacity (not size).
static void walking_buckets_sees_every_key(void)
{
    c_uset s;
    uset_init(&s, 4, TYPE_INT);
    for(int i = 0; i < 20; i++) uset_insert(&s, &i);
    int seen = 0;
    for(size_t i = 0; i < s.capacity; i++)
    {
        if(s.buckets[i].status == CSTL_BUCKET_OCCUPIED) seen++;
    }
    CHECK_EQ(seen, 20);
    uset_free(&s);
}

int main(void)
{
    RUN_TEST(umap_insert_get_update_remove);
    RUN_TEST(umap_churn_terminates);
    RUN_TEST(umap_failed_insert_leaves_map_unchanged);
    RUN_TEST(umap_failed_resize);
    RUN_TEST(uset_insert_find_remove);
    RUN_TEST(uset_churn_terminates);
    RUN_TEST(uset_failed_resize);
    RUN_TEST(walking_buckets_sees_every_key);
    return TEST_REPORT();
}
