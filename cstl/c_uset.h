#ifndef C_USET
#define C_USET

//#include "cstl.h"

typedef struct
{
    void* key;
    bucket_status status;
} c_uset_entry;

//Unordered Set struct
//Usage: c_uset set;
typedef struct 
{
    c_uset_entry* buckets;
    size_t capacity;
    size_t size;
    datatype k_type;
} c_uset;

//Unordered Set initialisation function - uset_init();
//Usage: uset_init(&set, capacity, datatype value);
static inline int uset_init(c_uset* s, size_t cap, datatype type)
{
    if(!s) return CSTL_ERROR_NULL_PTR;

    s->capacity = (cap>0) ? cap:16;
    s->size = 0;
    s->k_type = type;
    
    s->buckets = (c_uset_entry*)calloc(s->capacity, sizeof(c_uset_entry));

    if(!s->buckets) return CSTL_INIT_FAILED;

    return CSTL_SUCCESS;
}

//Hash Function
static inline size_t uset_hash(void* key, datatype type, size_t capacity)
{
    size_t hash = 5381;
    unsigned char* p = (unsigned char*) key;
    size_t size = _get_datatype_size(type);
    for(size_t i=0;i<size;i++)
    {
        hash = ((hash << 5) + hash) + p[i];
    }

    return hash%capacity;
}

//Function to resize the unordered_set upon hitting 0.7*capacity
static inline int uset_resize(c_uset* s)
{
    if(!s) return CSTL_ERROR_NULL_PTR;

    size_t old_cap = s->capacity;
    c_uset_entry* old_buckets = s->buckets;

    s->capacity = old_cap * 2;
    s->size = 0;

    s->buckets = (c_uset_entry*)calloc(s->capacity, sizeof(c_uset_entry));

    if(!s->buckets)
    {
        s->buckets = old_buckets;
        s->capacity = old_cap;
        return CSTL_ERROR_NOT_FOUND;
    }

    for(size_t i=0;i<old_cap;i++)
    {
        if(old_buckets[i].status == OCCUPIED)
        {
            size_t index = uset_hash(old_buckets[i].key, s->k_type, s->capacity);
            while(s->buckets[index].status == OCCUPIED)
            {
                index = (index + 1) % (s->capacity);
            }
            s->buckets[index].key = old_buckets[i].key;
            s->buckets[index].status = OCCUPIED;
            s->size++;
        }
    }

    free(old_buckets);
    return CSTL_SUCCESS;
}

//Insert function
//Usage: uset_insert(&set, &value)
static inline int uset_insert(c_uset* s, void* key)
{
    if(!s || !key) return CSTL_ERROR_NULL_PTR;

    if(s->size >= 0.7 * s->capacity)
    {
        if(uset_resize(s) != 0) return CSTL_ERROR_ALLOC_FAIL;
    }

    size_t k_size = _get_datatype_size(s->k_type);
    size_t index = uset_hash(key, s->k_type, s->capacity);

    size_t insert_index = (size_t)-1;
    size_t curr = index;

    while(s->buckets[curr].status != EMPTY)
    {
        if(s->buckets[curr].status == OCCUPIED)
        {
            if(memcmp(s->buckets[curr].key, key, k_size) == 0)
            {
                return CSTL_SUCCESS;
            }
        }

        else if(s->buckets[curr].status == DELETED && insert_index == (size_t)-1)
        {
            insert_index = curr;
        }

        curr = (curr + 1) % s->capacity;
        if(curr == index) break; //We have circled the whole set.
    }

    //If we have not found a deleted slot earlier, we use the empty one that we have found.
    if(insert_index == (size_t)-1) insert_index = curr;

    s->buckets[insert_index].key = malloc(k_size);
    if(!s->buckets[insert_index].key) return CSTL_ERROR_ALLOC_FAIL;

    memcpy(s->buckets[insert_index].key, key, k_size);
    s->buckets[insert_index].status = OCCUPIED;
    s->size++;

    return CSTL_SUCCESS;
}

//To check if a value is present in the set or not.
//Usage: uset_find(&set, &key);
static inline bool uset_find(c_uset* s, void* key)
{
    if(!s || !key) return false;
    
    size_t k_size = _get_datatype_size(s->k_type);
    size_t index = uset_hash(key, s->k_type, s->capacity);
    size_t start_index = index;

    while(s->buckets[index].status != EMPTY)
    {
        if(s->buckets[index].status == OCCUPIED)
        {
            if(memcmp(s->buckets[index].key, key, k_size) == 0)
            {
                return true;
            }
        }

        index = (index + 1) % s->capacity;
        if(index == start_index) break;
    }

    return false;
}

//Function to remove a value from the unordered set if it exists.
//Usage: uset_remove(&set, &key);
static inline int uset_remove(c_uset* s, void* key)
{
    if(!s || !key) return CSTL_ERROR_NULL_PTR;

    size_t k_size = _get_datatype_size(s->k_type);
    size_t index = uset_hash(key, s->k_type, s->capacity);
    size_t start_index = index;

    while(s->buckets[index].status != EMPTY)
    {
        if(s->buckets[index].status == OCCUPIED)
        {
            if(memcmp(s->buckets[index].key, key, k_size) == 0)
            {
                free(s->buckets[index].key);
                s->buckets[index].key = NULL;
                s->buckets[index].status = DELETED;
                s->size--;
                return CSTL_SUCCESS;
            }
        }
        index = (index + 1) % s->capacity;
        if(start_index == index) break;
    }
    
    //Key not found.
    return CSTL_ERROR_NOT_FOUND;
}

//Function to return the size of the set.
//Usage: int x = uset_size(&set);
static inline size_t uset_size(c_uset* s)
{
    if(!s) return 0;

    return s->size;
}

//Function to free the memory allocated to the set.
//Usage: uset_free(&set);
static inline void uset_free(c_uset* s)
{
    if(!s || !s->buckets) return;
    
    for(size_t i=0;i<s->capacity;i++)
    {
        if(s->buckets[i].status != EMPTY)
        {
            if(s->buckets[i].key)
            {
                free(s->buckets[i].key);
                s->buckets[i].key = NULL;
            }
        }
    }

    free(s->buckets);
    s->buckets = NULL;
    s->size = 0;
    s->capacity = 0;

    return;
}

#endif