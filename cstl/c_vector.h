#ifndef C_VECTOR
#define C_VECTOR

//c_vector name; - Declaring the vector.
//vector_init(&vector, 10, TYPE_INT); - That should initialise a vector of integers, with size of 10.
//push_back(&vector, &value, datatype); - That should first check if the data type matches and then push at the back.
//pop_back(&vector); - That should pop out the element from back, and return it.
//size_of_vec(&vector); - That should return the size of the vector.
//vector_free(&vector); - That frees the memory allocated to the vector.

//Define a vector
//Usage: c_vector vector;
typedef struct
{
    void* data;
    size_t capacity; //The capacity declared at the time of initialisation (usually 10). Needs realloc() when size>=capacity.
    size_t element_size; //The size in byte of a single element. This will be set at the time of vector initialisation, and will never change.
    size_t size; //The number of elements currently stored in the vector. Increments on push_back and decrements on pop_back.
    datatype type;
} c_vector;

// 1. Initializer
//This would initialise a vector with the specified data type and the memory.
//Usage: vector_init(&vector, 10, TYPE_INT);
static inline int vector_init(c_vector* v, size_t initial_size, datatype type) 
{
    if (!v) return -1;
    v->element_size = _get_datatype_size(type); //This returns the size of a single element according to the datatype
    v->size = 0; //Initialising size
    v->type = type; //Initialising the type mentioned during vector declaration
    v->capacity = (initial_size > 0) ? initial_size : 10; //Allocating an initial size of 10 if not mentioned size during declaration.
    v->data = malloc(v->capacity * v->element_size); //Allocating memory.
    return (v->data) ? 0 : -1; //Returning status.
}

// 2. Destructor
//This would free the memory occupied by the vector.
//Usage: vector_free(&vector);
static inline void vector_free(c_vector* v) 
{
    if (v && v->data) 
    {
        free(v->data);
        v->data = NULL;
        v->size = 0;
        v->capacity = 0;
    }
}

//3. push_back()
//This would push the value at the end of the vector
//First check the type of data that is being pushed. If it matches with the data type which was used to initialise the vector, and that there is still space in the vector, then push the element.
//Usage: push_back(&vector, 10, TYPE_INT);
static inline int push_back(c_vector* v, void* value, datatype val_type)
{
    if(!v || !value || v->type != val_type) return -1; //Checks if the vector is initialised or not, and that the value being pushed is of same datatype as the vector.

    if(v->size >= v->capacity)
    {
        size_t new_capacity = (v->capacity == 0) ? 1: (v->capacity*2); //If the capacity of vector is 0, make it to 1, else multiply the existing capacity by 2.
        void* new_ptr = realloc(v->data, new_capacity * v->element_size); //Re-allocating memory to incorporate the new data.

        if(!new_ptr) return -1; //Out of memory.

        v->data = new_ptr;
        v->capacity = new_capacity;
    }

    //We cast to (char*) because char is exactly 1-byte, allowing byte-pefect match
    void* target_address = (unsigned char*)v->data + (v->size * v->element_size);

    // Copy 'element_size' bytes from the user's value into the vector
    memcpy(target_address, value, v->element_size);

    //Increment the count of elements in the vector
    v->size++;

    return 0;
}

//4. pop_back()
//This function would pop from the end of the vector and return the popped element.
//First check if the vector is not empty. If it is, throw error, else return the element which is popped from the back
//Usage: int x = *(int*)pop_back(&vector);
static inline void* pop_back(c_vector* v)
{
    if(!v || v->size == 0) return NULL; //Check if the vector is empty.

    v->size--; //Decrement the size;

    return (unsigned char*)v->data + (v->size * v->element_size); //Returning the address of the element just removed.
}

//5. vector_get()
//This function would return a pointer to the element present at the location specified in the function declaration.
//First check if the location is inside the range of the vector size.
//Usage: int x = *(int*)vector_get(&vector, index);
static inline void* vector_get(c_vector* v, size_t index)
{
    if(!v || v->size == 0 || index>=v->size) return NULL; //Checking bounds

    return (unsigned char*)v->data + (index * v->element_size);
}

//6. size_of_vec()
//Function to find the number of elements present in the vector
static inline size_t size_of_vec(c_vector* v) 
{
    return v ? v->size : 0;
}

#endif