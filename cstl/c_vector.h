#ifndef C_VECTOR
#define C_VECTOR

//c_vector name; - Declaring the vector.
//vector_init(&vector, 10, TYPE_INT); - Initialises a vector of integers with an initial capacity of 10.
//vector_push_back(&vector, &value, TYPE_INT); - Checks the datatype matches, then copies the value to the back.
//vector_pop_back(&vector, &out); - Removes the last element, copying it into out (pass NULL to discard it).
//vector_get(&vector, index); - Returns a pointer to the element at index.
//vector_size(&vector); - Returns the number of elements in the vector.
//vector_free(&vector); - Frees the memory allocated to the vector.
//
//Guarantees:
//- vector_push_back is amortised O(1); the capacity doubles when full.
//- Pointers returned by vector_get are invalidated by any later push or pop on the same vector.

//Define a vector
//Usage: c_vector vector;
typedef struct
{
    void* data;
    size_t capacity; //The number of elements that fit before the next reallocation.
    size_t element_size; //The size in bytes of a single element. Set at initialisation and never changes.
    size_t size; //The number of elements currently stored in the vector.
    datatype type;
} c_vector;

// 1. Initializer
//Initialises a vector with the specified datatype and initial capacity (10 if 0 is given).
//Usage: vector_init(&vector, 10, TYPE_INT);
static inline int vector_init(c_vector* v, size_t initial_size, datatype type)
{
    if (!v) return CSTL_ERROR_NULL_PTR;

    v->data = NULL;
    v->size = 0;
    v->capacity = 0;
    v->type = type;
    v->element_size = cstl_internal_datatype_size(type);
    if (v->element_size == 0) return CSTL_ERROR_TYPE_MISMATCH;

    size_t capacity = (initial_size > 0) ? initial_size : 10;
    v->data = CSTL_MALLOC(capacity * v->element_size);
    if (!v->data) return CSTL_INIT_FAILED;

    v->capacity = capacity;
    return CSTL_SUCCESS;
}

// 2. Destructor
//Frees the memory occupied by the vector. Safe to call on a vector whose init failed.
//Usage: vector_free(&vector);
static inline void vector_free(c_vector* v)
{
    if (v && v->data)
    {
        CSTL_FREE(v->data);
        v->data = NULL;
        v->size = 0;
        v->capacity = 0;
    }
}

//3. vector_push_back()
//Copies the value to the end of the vector, growing it if needed.
//Usage: vector_push_back(&vector, &value, TYPE_INT);
static inline int vector_push_back(c_vector* v, void* value, datatype val_type)
{
    if(!v || !value || !v->data) return CSTL_ERROR_NULL_PTR;
    if(v->type != val_type) return CSTL_ERROR_TYPE_MISMATCH;

    if(v->size >= v->capacity)
    {
        size_t new_capacity = (v->capacity == 0) ? 1 : (v->capacity * 2);
        if(new_capacity > SIZE_MAX / v->element_size) return CSTL_ERROR_ALLOC_FAIL;

        void* new_ptr = CSTL_REALLOC(v->data, new_capacity * v->element_size);
        if(!new_ptr) return CSTL_ERROR_ALLOC_FAIL; //The vector is left unchanged.

        v->data = new_ptr;
        v->capacity = new_capacity;
    }

    void* target_address = (unsigned char*)v->data + (v->size * v->element_size);
    memcpy(target_address, value, v->element_size);
    v->size++;

    return CSTL_SUCCESS;
}

//4. vector_pop_back()
//Removes the last element. If out is not NULL, the element is copied into it first.
//Usage: int x; vector_pop_back(&vector, &x);
static inline int vector_pop_back(c_vector* v, void* out)
{
    if(!v) return CSTL_ERROR_NULL_PTR;
    if(v->size == 0) return CSTL_ERROR_EMPTY;

    v->size--;
    if(out)
    {
        memcpy(out, (unsigned char*)v->data + (v->size * v->element_size), v->element_size);
    }

    return CSTL_SUCCESS;
}

//5. vector_get()
//Returns a pointer to the element at index, or NULL if the index is out of bounds.
//Usage: int x = *(int*)vector_get(&vector, index);
static inline void* vector_get(c_vector* v, size_t index)
{
    if(!v || index >= v->size) return NULL;

    return (unsigned char*)v->data + (index * v->element_size);
}

//6. vector_size()
//Returns the number of elements in the vector.
static inline size_t vector_size(c_vector* v)
{
    return v ? v->size : 0;
}

#endif
