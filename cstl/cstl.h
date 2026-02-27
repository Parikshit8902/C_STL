#ifndef C_STL
#define C_STL

#include<stdio.h>
#include<stdint.h>
#include<stdlib.h>
#include<stdbool.h>
#include<stddef.h>
#include<string.h>

//An enum of values that need to be defined explicitely for declaring the type of data stored in any data structure used in the C_STL library.
typedef enum
{
    TYPE_BOOL,
    TYPE_INT,
    TYPE_CHAR,
    TYPE_FLOAT,
    TYPE_DOUBLE,
    TYPE_SIZE,
    TYPE_VOID_PTR
} datatype;

//Function to return the size of the type of data.
static inline size_t _get_datatype_size(datatype type)
{
    switch(type)
    {
        case TYPE_BOOL: return sizeof(bool);
        case TYPE_INT: return sizeof(int);
        case TYPE_CHAR: return sizeof(char);
        case TYPE_FLOAT: return sizeof(float);
        case TYPE_DOUBLE: return sizeof(double);
        case TYPE_SIZE: return sizeof(size_t);
        case TYPE_VOID_PTR: return sizeof(void*);
        default: return 0;
    }
}

typedef enum
{
    EMPTY,
    OCCUPIED,
    DELETED
} bucket_status;

#include "c_stl_status_codes.h"
#include "c_vector.h"
#include "c_stack.h"
#include "c_queue.h"
#include "c_reverse.h"
#include "c_sort.h"
#include "c_string.h"
#include "c_umap.h"
#include "c_uset.h"

#endif