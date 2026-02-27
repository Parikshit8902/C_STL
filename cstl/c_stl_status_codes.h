#ifndef C_STL_STATUS_CODES
#define C_STL_STATUS_CODES

#define CSTL_SUCCESS                0
#define CSTL_ERROR_TYPE_MISMATCH    1
#define CSTL_ERROR_ALLOC_FAIL       2  
#define CSTL_ERROR_EMPTY            3
#define CSTL_ERROR_FULL             4
#define CSTL_ERROR_NULL_PTR         5
#define CSTL_ERROR_NOT_FOUND        6
#define CSTL_INIT_FAILED            7
#define CSTL_INDEX_OOB              8

//Should be called by user to know the status of error
//Example usage
/*
int status = uset_insert(&set, &val);
if (status != CSTL_SUCCESS) 
{
    cstl_error(status); // Prints the error message
}
*/

static inline void cstl_error(int code) 
{
    switch(code) 
    {
        case CSTL_SUCCESS: printf("Success.\n"); break;
        case CSTL_ERROR_TYPE_MISMATCH: printf("Type Mismatch.\n"); break;
        case CSTL_ERROR_ALLOC_FAIL: printf("Allocation Failed.\n"); break;
        case CSTL_ERROR_EMPTY: printf("Container is Empty.\n"); break;
        case CSTL_ERROR_FULL: printf("Container is Full.\n"); break;
        case CSTL_ERROR_NOT_FOUND: printf("Key not found.\n"); break;
        case CSTL_INIT_FAILED: printf("Initialisation failed.\n"); break;
        case CSTL_INDEX_OOB: printf("Index out of bound.\n"); break;
        case CSTL_ERROR_NULL_PTR: printf("Null Pointer error.\n"); break;
        default: printf("Unknown Error.\n"); break;
    }
}

#endif