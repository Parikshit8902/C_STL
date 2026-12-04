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

//Returns a human-readable message for a status code. The library itself never prints.
//Usage: fprintf(stderr, "%s\n", cstl_strerror(status));
static inline const char* cstl_strerror(int code)
{
    switch(code)
    {
        case CSTL_SUCCESS: return "Success.";
        case CSTL_ERROR_TYPE_MISMATCH: return "Type Mismatch.";
        case CSTL_ERROR_ALLOC_FAIL: return "Allocation Failed.";
        case CSTL_ERROR_EMPTY: return "Container is Empty.";
        case CSTL_ERROR_FULL: return "Container is Full.";
        case CSTL_ERROR_NULL_PTR: return "Null Pointer error.";
        case CSTL_ERROR_NOT_FOUND: return "Key not found.";
        case CSTL_INIT_FAILED: return "Initialisation failed.";
        case CSTL_INDEX_OOB: return "Index out of bound.";
        default: return "Unknown Error.";
    }
}

//Convenience: prints the message for a status code to stdout. Only called explicitly by the user.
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
    printf("%s\n", cstl_strerror(code));
}

#endif
