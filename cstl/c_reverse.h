#ifndef C_REVERSE
#define C_REVERSE

//Reverses elements [start, end] (inclusive) of a contiguous array in place.
//Usage: c_reverse(vector.data, start, end, number_of_elements, datatype);

static inline int c_reverse(void* data, size_t start, size_t end, size_t size_of_structure, datatype type)
{
    if(!data) return CSTL_ERROR_NULL_PTR;

    size_t element_size = cstl_internal_datatype_size(type);

    if(element_size == 0) return CSTL_ERROR_TYPE_MISMATCH;
    if(start >= size_of_structure || end >= size_of_structure) return CSTL_INDEX_OOB;
    if(start >= end) return CSTL_SUCCESS;

    unsigned char* base = (unsigned char*) data;

    void* temp = CSTL_MALLOC(element_size);
    if(!temp) return CSTL_ERROR_ALLOC_FAIL;

    while(start < end)
    {
        unsigned char* left = base + (start * element_size);
        unsigned char* right = base + (end * element_size);
        memcpy(temp, left, element_size);
        memcpy(left, right, element_size);
        memcpy(right, temp, element_size);
        start++;
        end--;
    }

    CSTL_FREE(temp);
    return CSTL_SUCCESS;
}

#endif
