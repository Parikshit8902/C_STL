#ifndef C_STACK
#define C_STACK

//c_stack st; - Declares a stack
//stack_init(&c_stack, size, datatype); - Initialises the stack with the datatype specified and the size;
//stack_push(&c_stack, value, datatype); - Pushes data into the stack.
//stack_pop(&c_stack); - Pops an element and returns it.
//stack_top(&c_stack; - Returns the element at the top of the stack.
//stack_size(&c_stack); - Returns the size of the stack.
//stack_free(&c_stack); - Frees the memory allocated to the stack.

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
//Usage: stack_init(&stack, size, datatype);
static inline int stack_init(c_stack* st, size_t stack_size, datatype type)
{
    if(!st) return CSTL_ERROR_NULL_PTR;
    st->element_size = _get_datatype_size(type);
    st->size = 0;
    st->type = type;
    st->capacity = (stack_size > 0)?stack_size:10;
    st->data = malloc(st->capacity * st->element_size);
    return (st->data != NULL) ? CSTL_SUCCESS:CSTL_INIT_FAILED ;
}

//3. Destructor - free stack memory
//Usage: stack_free(&stack);
static inline void stack_free(c_stack* st)
{
    if(st && st->data)
    {
        free(st->data);
        st->data = NULL;
        st->size = 0;
        st->capacity = 0;
    }
}

//4. Pushing an element into the stack - stack_push()
//Usage: stack_push(&stack, &value, datatype);
static inline int stack_push(c_stack* st, void* value, datatype val_type)
{
    if(!st || !value) return CSTL_ERROR_NULL_PTR;
    if(st->type != val_type) return CSTL_ERROR_TYPE_MISMATCH;
    if(st->size >= st->capacity)
    {
        printf("Stack Overflow.\n");
        return CSTL_ERROR_FULL;
    }

    void* target_address = (unsigned char*)st->data + (st->size * st->element_size);
    memcpy(target_address, value, st->element_size);
    st->size++;
    return CSTL_SUCCESS;
}

//5. Popping an element from the stack - stack_pop()
//Usage: int x = *(int*)stack_pop(&stack);
static inline void* stack_pop(c_stack* st)
{
    if(!st) return NULL;
    if(st->size == 0)
    {
        printf("The stack is empty, cannot pop.\n");
        return NULL;
    }
    st->size--;
    return (unsigned char*)st->data + (st->size * st->element_size);
}

//6. Returning the element at the top of the stack - stack_top()
//Usage: int y = *(int*)stack_top(&stack);
static inline void* stack_top(c_stack* st)
{
    if(!st) return NULL;
    if(st->size == 0)
    {
        printf("The stack is empty, nothing at the top\n");
        return NULL;
    }
    return (unsigned char*)st->data + ((st->size - 1)*(st->element_size));
}

//7. Returning the size of the stack - stack_size()
//Usage: stack_size(&stack);
static inline size_t stack_size(c_stack* st)
{
    return st?st->size:0;
}

#endif