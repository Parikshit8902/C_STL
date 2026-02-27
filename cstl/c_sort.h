#ifndef C_SORT
#define C_SORT

//#include "cstl.h"

#define ASC 0
#define DESC 1

static inline void cstl_swap(void* a, void* b, void* temp, size_t size)
{
    memcpy(temp, a, size);
    memcpy(a, b, size);
    memcpy(b, temp, size);
}

static inline int compare_values(void* a, void* b, datatype type)
{
    switch(type)
    {
        case TYPE_BOOL: return (*(bool*)a - *(bool*)b);
        case TYPE_INT: return (*(int*)a > *(int*)b) - (*(int*)a < *(int*)b);
        case TYPE_CHAR: return (*(char*)a > *(char*)b) - (*(char*)a < *(char*)b);
        case TYPE_FLOAT: return (*(float*)a > *(float*)b) - (*(float*)a < *(float*)b);
        case TYPE_DOUBLE: return (*(double*)a > *(double*)b) - (*(double*)a < *(double*)b);
        case TYPE_SIZE: return (*(size_t*)a > *(size_t*)b) - (*(size_t*)a < *(size_t*)b);
        default: break;
    }
    return 0;
}

static inline int partition(void* data, int start, int end, int flg, void* temp, datatype type)
{
    size_t element_size = _get_datatype_size(type);
    unsigned char* base = (unsigned char*)data;
    void* pivot = base + (end * element_size);
    int i = start-1;
    
    for(int j = start; j < end;j++)
    {
        void* current = base + (j * element_size);
        int cmp = compare_values(current, pivot, type);

        if((flg == ASC && cmp <= 0) || (flg == DESC && cmp >= 0))
        {
            i++;
            cstl_swap(base + (i * element_size), current, temp, element_size);
        }
    }
    cstl_swap((base + (i + 1) * element_size), pivot, temp, element_size);
    return i + 1;
}

//quick_sort recursive callback function
static inline int quick_sort(void* data, int start, int end, int flg, void* temp, datatype type)
{
    if(start < end)
    {
        int p = partition(data, start, end, flg, temp, type);
        quick_sort(data, start, p-1, flg, temp, type);
        quick_sort(data, p+1, end, flg, temp, type);
    }

    return 0;
}

//c_sort(&data, start, end, size_of_structure, datatype, flag)
static inline int c_sort(void* data, size_t start, size_t end, size_t size_of_structure, int flg, datatype type)
{
    if(!data) return CSTL_ERROR_NULL_PTR;
    size_t element_size = _get_datatype_size(type);
    if(element_size == 0) return CSTL_ERROR_TYPE_MISMATCH;
    if(start >= size_of_structure || end >= size_of_structure) return CSTL_INDEX_OOB;
    if(start >= end) return CSTL_SUCCESS;

    void* temp = malloc(element_size);
    if(!temp) return CSTL_ERROR_ALLOC_FAIL;
    quick_sort(data, start, end, flg, temp, type);

    free(temp);

    return CSTL_SUCCESS;
}

#endif