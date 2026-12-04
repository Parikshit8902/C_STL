#ifndef C_SORT
#define C_SORT

//Sorts elements [start, end] (inclusive) of a contiguous array in place using quicksort.
//Usage: c_sort(vector.data, start, end, number_of_elements, CSTL_ASC, datatype);
//
//Guarantees:
//- O(n log n) on typical, already-sorted, reverse-sorted and all-equal input (median-of-three pivot).
//- Recursion depth is at most about log2(n), so large arrays cannot overflow the call stack.
//- The sort is not stable.
//- TYPE_VOID_PTR has no defined ordering and is rejected with CSTL_ERROR_TYPE_MISMATCH.

#define CSTL_ASC 0
#define CSTL_DESC 1

static inline void cstl_internal_swap(void* a, void* b, void* temp, size_t size)
{
    memcpy(temp, a, size);
    memcpy(a, b, size);
    memcpy(b, temp, size);
}

//Three-way comparison: negative if a < b, 0 if equal, positive if a > b.
static inline int cstl_internal_compare(const void* a, const void* b, datatype type)
{
    switch(type)
    {
        case TYPE_BOOL: return (*(const bool*)a > *(const bool*)b) - (*(const bool*)a < *(const bool*)b);
        case TYPE_INT: return (*(const int*)a > *(const int*)b) - (*(const int*)a < *(const int*)b);
        case TYPE_CHAR: return (*(const char*)a > *(const char*)b) - (*(const char*)a < *(const char*)b);
        case TYPE_FLOAT: return (*(const float*)a > *(const float*)b) - (*(const float*)a < *(const float*)b);
        case TYPE_DOUBLE: return (*(const double*)a > *(const double*)b) - (*(const double*)a < *(const double*)b);
        case TYPE_SIZE: return (*(const size_t*)a > *(const size_t*)b) - (*(const size_t*)a < *(const size_t*)b);
        default: break;
    }
    return 0;
}

//Internal: true if a must come before b in the requested order.
static inline bool cstl_internal_before(const void* a, const void* b, int flg, datatype type)
{
    int cmp = cstl_internal_compare(a, b, type);
    return (flg == CSTL_DESC) ? (cmp > 0) : (cmp < 0);
}

//Internal: Hoare partition of [lo, hi] with a median-of-three pivot.
//Returns p with lo <= p < hi such that every element of [lo, p] is not after any element of [p+1, hi].
//scratch must hold two elements: one for the pivot copy and one for swapping.
static inline size_t cstl_internal_partition(unsigned char* base, size_t lo, size_t hi, size_t es, int flg, datatype type, unsigned char* scratch)
{
    size_t mid = lo + (hi - lo) / 2;
    unsigned char* pivot = scratch;
    unsigned char* temp = scratch + es;

    //Order lo, mid, hi so that the median sits at mid and the ends act as sentinels.
    if(cstl_internal_before(base + mid * es, base + lo * es, flg, type)) cstl_internal_swap(base + mid * es, base + lo * es, temp, es);
    if(cstl_internal_before(base + hi * es, base + lo * es, flg, type)) cstl_internal_swap(base + hi * es, base + lo * es, temp, es);
    if(cstl_internal_before(base + hi * es, base + mid * es, flg, type)) cstl_internal_swap(base + hi * es, base + mid * es, temp, es);
    memcpy(pivot, base + mid * es, es);

    size_t i = lo;
    size_t j = hi;
    for(;;)
    {
        while(cstl_internal_before(base + i * es, pivot, flg, type)) i++;
        while(cstl_internal_before(pivot, base + j * es, flg, type)) j--;
        if(i >= j) return j;
        cstl_internal_swap(base + i * es, base + j * es, temp, es);
        i++;
        j--;
    }
}

//Internal: sorts [lo, hi]. Recurses into the smaller part and loops over the larger one.
static inline void cstl_internal_quick_sort(unsigned char* base, size_t lo, size_t hi, size_t es, int flg, datatype type, unsigned char* scratch)
{
    while(lo < hi)
    {
        size_t p = cstl_internal_partition(base, lo, hi, es, flg, type, scratch);
        if(p - lo < hi - p)
        {
            cstl_internal_quick_sort(base, lo, p, es, flg, type, scratch);
            lo = p + 1;
        }
        else
        {
            cstl_internal_quick_sort(base, p + 1, hi, es, flg, type, scratch);
            hi = p;
        }
    }
}

//c_sort(data, start, end, number_of_elements, CSTL_ASC or CSTL_DESC, datatype)
static inline int c_sort(void* data, size_t start, size_t end, size_t size_of_structure, int flg, datatype type)
{
    if(!data) return CSTL_ERROR_NULL_PTR;
    size_t element_size = cstl_internal_datatype_size(type);
    if(element_size == 0 || type == TYPE_VOID_PTR) return CSTL_ERROR_TYPE_MISMATCH;
    if(start >= size_of_structure || end >= size_of_structure) return CSTL_INDEX_OOB;
    if(start >= end) return CSTL_SUCCESS;

    unsigned char* scratch = (unsigned char*)CSTL_MALLOC(2 * element_size);
    if(!scratch) return CSTL_ERROR_ALLOC_FAIL;

    cstl_internal_quick_sort((unsigned char*)data, start, end, element_size, flg, type, scratch);

    CSTL_FREE(scratch);
    return CSTL_SUCCESS;
}

#endif
