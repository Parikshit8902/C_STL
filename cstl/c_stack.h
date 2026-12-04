#ifndef C_STACK
#define C_STACK

//c_stack st; - Declares a stack
//stack_init(&st, capacity, datatype); - Initialises a fixed-capacity stack with the datatype specified.
//stack_push(&st, &value, datatype); - Copies a value onto the top of the stack.
//stack_pop(&st, &out); - Removes the top element, copying it into out (pass NULL to discard it).
//stack_top(&st); - Returns a pointer to the element at the top of the stack.
//stack_size(&st); - Returns the number of elements in the stack.
//stack_free(&st); - Frees the memory allocated to the stack.
//
//Guarantees:
//- Push, pop and top are O(1). The capacity is fixed; pushing onto a full stack returns CSTL_ERROR_FULL.
//- The pointer returned by stack_top is invalidated by any later push or pop on the same stack.

//c_stack
//1. Declaration - c_stack st;
typedef struct
{
    void* data;
    size_t size;
    size_t capacity;
    size_t element_size;
    datatype type;
} c_stack;

//2. Stack Initialisation
//Usage: stack_init(&stack, capacity, datatype);
static inline int stack_init(c_stack* st, size_t stack_size, datatype type)
{
    if(!st) return CSTL_ERROR_NULL_PTR;

    st->data = NULL;
    st->size = 0;
    st->capacity = 0;
    st->type = type;
    st->element_size = cstl_internal_datatype_size(type);
    if(st->element_size == 0) return CSTL_ERROR_TYPE_MISMATCH;

    size_t capacity = (stack_size > 0) ? stack_size : 10;
    st->data = CSTL_MALLOC(capacity * st->element_size);
    if(!st->data) return CSTL_INIT_FAILED;

    st->capacity = capacity;
    return CSTL_SUCCESS;
}

//3. Destructor - free stack memory
//Usage: stack_free(&stack);
static inline void stack_free(c_stack* st)
{
    if(st && st->data)
    {
        CSTL_FREE(st->data);
        st->data = NULL;
        st->size = 0;
        st->capacity = 0;
    }
}

//4. Pushing an element into the stack - stack_push()
//Usage: stack_push(&stack, &value, datatype);
static inline int stack_push(c_stack* st, void* value, datatype val_type)
{
    if(!st || !value || !st->data) return CSTL_ERROR_NULL_PTR;
    if(st->type != val_type) return CSTL_ERROR_TYPE_MISMATCH;
    if(st->size >= st->capacity) return CSTL_ERROR_FULL;

    void* target_address = (unsigned char*)st->data + (st->size * st->element_size);
    memcpy(target_address, value, st->element_size);
    st->size++;
    return CSTL_SUCCESS;
}

//5. Popping an element from the stack - stack_pop()
//If out is not NULL, the removed element is copied into it.
//Usage: int x; stack_pop(&stack, &x);
static inline int stack_pop(c_stack* st, void* out)
{
    if(!st) return CSTL_ERROR_NULL_PTR;
    if(st->size == 0) return CSTL_ERROR_EMPTY;

    st->size--;
    if(out)
    {
        memcpy(out, (unsigned char*)st->data + (st->size * st->element_size), st->element_size);
    }
    return CSTL_SUCCESS;
}

//6. Returning the element at the top of the stack - stack_top()
//Returns NULL if the stack is empty.
//Usage: int y = *(int*)stack_top(&stack);
static inline void* stack_top(c_stack* st)
{
    if(!st || st->size == 0) return NULL;
    return (unsigned char*)st->data + ((st->size - 1) * (st->element_size));
}

//7. Returning the size of the stack - stack_size()
//Usage: stack_size(&stack);
static inline size_t stack_size(c_stack* st)
{
    return st ? st->size : 0;
}

#endif
