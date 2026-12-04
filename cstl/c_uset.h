#ifndef C_USET
#define C_USET

//Unordered set: open addressing with linear probing.
//c_uset set; - Declares a set.
//uset_init(&set, capacity, datatype); - Initialises the set (capacity 16 if 0 is given).
//uset_insert(&set, &key); - Copies the key in if it is not already present.
//uset_find(&set, &key); - Returns true if the key is present.
//uset_remove(&set, &key); - Removes the key.
//uset_size(&set); - Returns the number of keys.
//uset_free(&set); - Frees the set and every key it owns.
//
//Guarantees:
//- Insert, find and remove are O(1) on average.
//- Slots that are occupied or deleted never exceed 70% of the capacity, so probing always terminates.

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
    size_t size; //Number of OCCUPIED buckets.
    size_t deleted; //Number of DELETED buckets (tombstones). Cleared on every rehash.
    datatype k_type;
} c_uset;

//Unordered Set initialisation function - uset_init();
//Usage: uset_init(&set, capacity, datatype);
static inline int uset_init(c_uset* s, size_t cap, datatype type)
{
    if(!s) return CSTL_ERROR_NULL_PTR;

    s->buckets = NULL;
    s->capacity = 0;
    s->size = 0;
    s->deleted = 0;
    s->k_type = type;
    if(cstl_internal_datatype_size(type) == 0) return CSTL_ERROR_TYPE_MISMATCH;

    size_t capacity = (cap > 0) ? cap : 16;
    s->buckets = (c_uset_entry*)CSTL_CALLOC(capacity, sizeof(c_uset_entry));
    if(!s->buckets) return CSTL_INIT_FAILED;

    s->capacity = capacity;
    return CSTL_SUCCESS;
}

//Hash Function (djb2 over the key's bytes). Called internally.
static inline size_t uset_hash(void* key, datatype type, size_t capacity)
{
    size_t hash = 5381;
    unsigned char* p = (unsigned char*) key;
    size_t size = cstl_internal_datatype_size(type);
    for(size_t i = 0; i < size; i++)
    {
        hash = ((hash << 5) + hash) + p[i];
    }

    return hash % capacity;
}

//Internal: moves every OCCUPIED key into a fresh bucket array of new_capacity, dropping all tombstones.
//On allocation failure the set is left unchanged.
static inline int cstl_internal_uset_rehash(c_uset* s, size_t new_capacity)
{
    c_uset_entry* new_buckets = (c_uset_entry*)CSTL_CALLOC(new_capacity, sizeof(c_uset_entry));
    if(!new_buckets) return CSTL_ERROR_ALLOC_FAIL;

    for(size_t i = 0; i < s->capacity; i++)
    {
        if(s->buckets[i].status == CSTL_BUCKET_OCCUPIED)
        {
            size_t index = uset_hash(s->buckets[i].key, s->k_type, new_capacity);
            while(new_buckets[index].status == CSTL_BUCKET_OCCUPIED)
            {
                index = (index + 1) % new_capacity;
            }
            new_buckets[index] = s->buckets[i];
        }
    }

    CSTL_FREE(s->buckets);
    s->buckets = new_buckets;
    s->capacity = new_capacity;
    s->deleted = 0;
    return CSTL_SUCCESS;
}

//Doubles the capacity of the set and rehashes every key. Called internally.
static inline int uset_resize(c_uset* s)
{
    if(!s || !s->buckets) return CSTL_ERROR_NULL_PTR;
    if(s->capacity > SIZE_MAX / 2 / sizeof(c_uset_entry)) return CSTL_ERROR_ALLOC_FAIL;
    return cstl_internal_uset_rehash(s, s->capacity * 2);
}

//Internal: index of the OCCUPIED bucket holding key, or capacity if the key is absent.
static inline size_t cstl_internal_uset_find(c_uset* s, void* key)
{
    size_t k_size = cstl_internal_datatype_size(s->k_type);
    size_t index = uset_hash(key, s->k_type, s->capacity);

    for(size_t probes = 0; probes < s->capacity; probes++)
    {
        c_uset_entry* b = &s->buckets[index];
        if(b->status == CSTL_BUCKET_EMPTY) break;
        if(b->status == CSTL_BUCKET_OCCUPIED && memcmp(b->key, key, k_size) == 0) return index;
        index = (index + 1) % s->capacity;
    }
    return s->capacity;
}

//Insert function. Inserting a key that is already present succeeds without changing the set.
//Usage: uset_insert(&set, &value)
static inline int uset_insert(c_uset* s, void* key)
{
    if(!s || !key || !s->buckets) return CSTL_ERROR_NULL_PTR;

    if(cstl_internal_uset_find(s, key) != s->capacity) return CSTL_SUCCESS;

    //Keep OCCUPIED + DELETED below 70% of capacity so an EMPTY bucket always exists.
    //Grow if live keys alone are past 35%; otherwise rehash at the same size to clear tombstones.
    if((s->size + s->deleted + 1) * 10 > s->capacity * 7)
    {
        int status = ((s->size + 1) * 20 > s->capacity * 7) ? uset_resize(s) : cstl_internal_uset_rehash(s, s->capacity);
        if(status != CSTL_SUCCESS) return status;
    }

    size_t k_size = cstl_internal_datatype_size(s->k_type);
    void* key_copy = CSTL_MALLOC(k_size);
    if(!key_copy) return CSTL_ERROR_ALLOC_FAIL;
    memcpy(key_copy, key, k_size);

    //The key is absent, so the first EMPTY or DELETED bucket on its probe path is free.
    size_t index = uset_hash(key, s->k_type, s->capacity);
    while(s->buckets[index].status == CSTL_BUCKET_OCCUPIED)
    {
        index = (index + 1) % s->capacity;
    }

    if(s->buckets[index].status == CSTL_BUCKET_DELETED) s->deleted--;
    s->buckets[index].key = key_copy;
    s->buckets[index].status = CSTL_BUCKET_OCCUPIED;
    s->size++;

    return CSTL_SUCCESS;
}

//To check if a value is present in the set or not.
//Usage: uset_find(&set, &key);
static inline bool uset_find(c_uset* s, void* key)
{
    if(!s || !key || !s->buckets) return false;
    return cstl_internal_uset_find(s, key) != s->capacity;
}

//Function to remove a value from the unordered set if it exists.
//Usage: uset_remove(&set, &key);
static inline int uset_remove(c_uset* s, void* key)
{
    if(!s || !key || !s->buckets) return CSTL_ERROR_NULL_PTR;

    size_t index = cstl_internal_uset_find(s, key);
    if(index == s->capacity) return CSTL_ERROR_NOT_FOUND;

    CSTL_FREE(s->buckets[index].key);
    s->buckets[index].key = NULL;
    s->buckets[index].status = CSTL_BUCKET_DELETED;
    s->size--;
    s->deleted++;
    return CSTL_SUCCESS;
}

//Function to return the number of keys in the set.
//Usage: size_t x = uset_size(&set);
static inline size_t uset_size(c_uset* s)
{
    return s ? s->size : 0;
}

//Function to free the memory allocated to the set.
//Usage: uset_free(&set);
static inline void uset_free(c_uset* s)
{
    if(!s || !s->buckets) return;

    for(size_t i = 0; i < s->capacity; i++)
    {
        if(s->buckets[i].status == CSTL_BUCKET_OCCUPIED)
        {
            CSTL_FREE(s->buckets[i].key);
        }
    }

    CSTL_FREE(s->buckets);
    s->buckets = NULL;
    s->size = 0;
    s->deleted = 0;
    s->capacity = 0;
}

#endif
