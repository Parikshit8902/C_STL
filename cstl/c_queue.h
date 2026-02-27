#ifndef C_QUEUE
#define C_QUEUE

//#include "cstl.h"

//FIFO Queue
//c_queue q; - Declares a Queue
//queue_init(&q, size, datatype);
//queue_push(&q, value, datatype); - Pushes data into theback of the queue.
//queue_pop(&q); - Pops an element from the front and returns it.
//queue_size(&q); - Returns the size of the queue.
//queue_free(&q); - Frees the memory allocated to the queue.

//For inserting an element in the queue, the head index would be incremented - acting as a producer
//For removing an element from the queue, the tail index would be incremented - acting as a consumer
//For checking if the queue is empty, if the head index == tail index, then it is empty.
//For checking if the queue is full, if head pointer + 1 == tail pointer, then it is full.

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
//Usage: queue_init(&q, size, dataype);
static inline int queue_init(c_queue* q, size_t qsize, datatype dtype)
{
    if(!q) return CSTL_INIT_FAILED;
    q->element_size = _get_datatype_size(dtype);
    q->size = 0;
    q->type = dtype;
    q->capacity = (qsize > 0) ? qsize:10;
    q->data = malloc(q->element_size * q->capacity);
    q->head = 0;
    q->tail = 0;
    return (q->data) ? CSTL_SUCCESS:CSTL_ERROR_ALLOC_FAIL;
}

//3. Destructor - queue_free()
//Usage: queue_free(&q)
static inline void queue_free(c_queue* q)
{
    if(q && q->data)
    {
        free(q->data);
        q->data = NULL;
        q->head = q->tail = 0;
        q->size = 0;
        q->capacity = 0;
    }
}

//4. Pushing an element into the queue - queue_push();
//Usage: queue_push(&q, value, datatype);
static inline int queue_push(c_queue* q, void* value, datatype val_type)
{
    if(!q || !value) return CSTL_ERROR_NULL_PTR;
    if(q->type != val_type) return CSTL_ERROR_TYPE_MISMATCH;
    if(q->size == q->capacity)
    {
        printf("The queue is full, can't push.\n");
        return CSTL_ERROR_FULL;
    }

    unsigned char* base = (unsigned char*)q->data;
    void* target_address = base + (q->head * q->element_size);
    memcpy(target_address, value, q->element_size);
    q->head = (q->head + 1) % (q->capacity);
    q->size++;
    return CSTL_SUCCESS;
}

//5. Removing an element from the queue - queue_pop();
//Usage: int x = *(int*) queue_pop(&q);
static inline void* queue_pop(c_queue* q)
{
    if(!q) return NULL;
    if(q->size == 0)
    {
        printf("The queue is empty, can't remove.\n");
        return NULL;
    }

    void* value = (unsigned char*)q->data + (q->tail * q->element_size);
    q->tail = (q->tail + 1) % (q->capacity);
    q->size--;
    return value;
}

//6. Returning the size of the queue - queue_size();
//Usage: queue_size(&q);
static inline size_t queue_size(c_queue* q)
{
    return q ? q->size : 0;
}

#endif