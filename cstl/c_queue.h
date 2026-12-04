#ifndef C_QUEUE
#define C_QUEUE

//FIFO Queue, implemented as a circular buffer.
//c_queue q; - Declares a Queue
//queue_init(&q, capacity, datatype); - Initialises a fixed-capacity queue.
//queue_push(&q, &value, datatype); - Copies a value onto the back of the queue.
//queue_pop(&q, &out); - Removes the front element, copying it into out (pass NULL to discard it).
//queue_size(&q); - Returns the number of elements in the queue.
//queue_free(&q); - Frees the memory allocated to the queue.
//
//Guarantees:
//- Push and pop are O(1). The capacity is fixed; pushing onto a full queue returns CSTL_ERROR_FULL.

//head is the index the next push writes to (producer); tail is the index the next pop reads from (consumer).

//C_Queue
//1. Declaration - c_queue q;
typedef struct
{
    void* data;
    size_t head;
    size_t tail;
    size_t capacity;
    size_t size;
    size_t element_size;
    datatype type;
} c_queue;

//2. Initialisation - queue_init();
//Usage: queue_init(&q, capacity, datatype);
static inline int queue_init(c_queue* q, size_t qsize, datatype dtype)
{
    if(!q) return CSTL_ERROR_NULL_PTR;

    q->data = NULL;
    q->head = 0;
    q->tail = 0;
    q->size = 0;
    q->capacity = 0;
    q->type = dtype;
    q->element_size = cstl_internal_datatype_size(dtype);
    if(q->element_size == 0) return CSTL_ERROR_TYPE_MISMATCH;

    size_t capacity = (qsize > 0) ? qsize : 10;
    q->data = CSTL_MALLOC(q->element_size * capacity);
    if(!q->data) return CSTL_INIT_FAILED;

    q->capacity = capacity;
    return CSTL_SUCCESS;
}

//3. Destructor - queue_free()
//Usage: queue_free(&q)
static inline void queue_free(c_queue* q)
{
    if(q && q->data)
    {
        CSTL_FREE(q->data);
        q->data = NULL;
        q->head = q->tail = 0;
        q->size = 0;
        q->capacity = 0;
    }
}

//4. Pushing an element into the queue - queue_push();
//Usage: queue_push(&q, &value, datatype);
static inline int queue_push(c_queue* q, void* value, datatype val_type)
{
    if(!q || !value || !q->data) return CSTL_ERROR_NULL_PTR;
    if(q->type != val_type) return CSTL_ERROR_TYPE_MISMATCH;
    if(q->size == q->capacity) return CSTL_ERROR_FULL;

    unsigned char* base = (unsigned char*)q->data;
    memcpy(base + (q->head * q->element_size), value, q->element_size);
    q->head = (q->head + 1) % (q->capacity);
    q->size++;
    return CSTL_SUCCESS;
}

//5. Removing an element from the queue - queue_pop();
//If out is not NULL, the removed element is copied into it.
//Usage: int x; queue_pop(&q, &x);
static inline int queue_pop(c_queue* q, void* out)
{
    if(!q) return CSTL_ERROR_NULL_PTR;
    if(q->size == 0) return CSTL_ERROR_EMPTY;

    if(out)
    {
        memcpy(out, (unsigned char*)q->data + (q->tail * q->element_size), q->element_size);
    }
    q->tail = (q->tail + 1) % (q->capacity);
    q->size--;
    return CSTL_SUCCESS;
}

//6. Returning the size of the queue - queue_size();
//Usage: queue_size(&q);
static inline size_t queue_size(c_queue* q)
{
    return q ? q->size : 0;
}

#endif
