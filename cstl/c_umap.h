#ifndef C_UMAP
#define C_UMAP

//Unordered map: open addressing with linear probing.
//c_umap map; - Declares a map.
//umap_init(&map, capacity, key_datatype, value_datatype); - Initialises the map (capacity 16 if 0 is given).
//umap_insert(&map, &key, &value); - Copies in a key-value pair, or updates the value if the key exists.
//umap_get(&map, &key); - Returns a pointer to the value stored at key, or NULL.
//umap_remove(&map, &key); - Removes the key-value pair.
//umap_size(&map); - Returns the number of key-value pairs.
//umap_free(&map); - Frees the map and every key and value it owns.
//
//Guarantees:
//- Insert, get and remove are O(1) on average.
//- Slots that are occupied or deleted never exceed 70% of the capacity, so probing always terminates.
//- Pointers returned by umap_get stay valid until that key is removed or the map is freed.

//Used to store the status of a key-value pair.
typedef struct
{
    void* key;
    void* value;
    bucket_status status;
} c_umap_entry;

//Unordered Map struct
//Usage: c_umap map;
typedef struct
{
    c_umap_entry* buckets;
    size_t capacity;
    size_t size; //Number of OCCUPIED buckets.
    size_t deleted; //Number of DELETED buckets (tombstones). Cleared on every rehash.
    datatype key_type;
    datatype val_type;
} c_umap;

//Unordered Map initialisation function - umap_init();
//Usage: umap_init(&umap, capacity, datatype_key, datatype_val);
static inline int umap_init(c_umap* m, size_t cap, datatype key_type, datatype val_type)
{
    if(!m) return CSTL_ERROR_NULL_PTR;

    m->buckets = NULL;
    m->capacity = 0;
    m->size = 0;
    m->deleted = 0;
    m->key_type = key_type;
    m->val_type = val_type;
    if(cstl_internal_datatype_size(key_type) == 0 || cstl_internal_datatype_size(val_type) == 0) return CSTL_ERROR_TYPE_MISMATCH;

    size_t capacity = (cap > 0) ? cap : 16;
    m->buckets = (c_umap_entry*)CSTL_CALLOC(capacity, sizeof(c_umap_entry));
    if(!m->buckets) return CSTL_INIT_FAILED;

    m->capacity = capacity;
    return CSTL_SUCCESS;
}

//Hash Function (djb2 over the key's bytes). Called internally.
static inline size_t umap_hash(void* key, datatype type, size_t capacity)
{
    size_t hash = 5381;
    size_t key_size = cstl_internal_datatype_size(type);
    unsigned char* p = (unsigned char*)key;

    for(size_t i = 0; i < key_size; i++)
    {
        hash = ((hash << 5) + hash) + p[i];
    }

    return hash % capacity;
}

//Internal: moves every OCCUPIED entry into a fresh bucket array of new_capacity, dropping all tombstones.
//On allocation failure the map is left unchanged.
static inline int cstl_internal_umap_rehash(c_umap* m, size_t new_capacity)
{
    c_umap_entry* new_buckets = (c_umap_entry*)CSTL_CALLOC(new_capacity, sizeof(c_umap_entry));
    if(!new_buckets) return CSTL_ERROR_ALLOC_FAIL;

    for(size_t i = 0; i < m->capacity; i++)
    {
        if(m->buckets[i].status == CSTL_BUCKET_OCCUPIED)
        {
            size_t index = umap_hash(m->buckets[i].key, m->key_type, new_capacity);
            while(new_buckets[index].status == CSTL_BUCKET_OCCUPIED)
            {
                index = (index + 1) % new_capacity;
            }
            new_buckets[index] = m->buckets[i];
        }
    }

    CSTL_FREE(m->buckets);
    m->buckets = new_buckets;
    m->capacity = new_capacity;
    m->deleted = 0;
    return CSTL_SUCCESS;
}

//Doubles the capacity of the map and rehashes every entry. Called internally.
static inline int umap_resize(c_umap* m)
{
    if(!m || !m->buckets) return CSTL_ERROR_NULL_PTR;
    if(m->capacity > SIZE_MAX / 2 / sizeof(c_umap_entry)) return CSTL_ERROR_ALLOC_FAIL;
    return cstl_internal_umap_rehash(m, m->capacity * 2);
}

//Internal: index of the OCCUPIED bucket holding key, or capacity if the key is absent.
static inline size_t cstl_internal_umap_find(c_umap* m, void* key)
{
    size_t k_size = cstl_internal_datatype_size(m->key_type);
    size_t index = umap_hash(key, m->key_type, m->capacity);

    for(size_t probes = 0; probes < m->capacity; probes++)
    {
        c_umap_entry* b = &m->buckets[index];
        if(b->status == CSTL_BUCKET_EMPTY) break;
        if(b->status == CSTL_BUCKET_OCCUPIED && memcmp(b->key, key, k_size) == 0) return index;
        index = (index + 1) % m->capacity;
    }
    return m->capacity;
}

//Insert function. Updates the value in place if the key already exists.
//Usage: umap_insert(&map, &key, &value);
static inline int umap_insert(c_umap* m, void* key, void* value)
{
    if(!m || !key || !value || !m->buckets) return CSTL_ERROR_NULL_PTR;

    size_t k_size = cstl_internal_datatype_size(m->key_type);
    size_t v_size = cstl_internal_datatype_size(m->val_type);

    size_t found = cstl_internal_umap_find(m, key);
    if(found != m->capacity)
    {
        memcpy(m->buckets[found].value, value, v_size);
        return CSTL_SUCCESS;
    }

    //Keep OCCUPIED + DELETED below 70% of capacity so an EMPTY bucket always exists.
    //Grow if live entries alone are past 35%; otherwise rehash at the same size to clear tombstones.
    if((m->size + m->deleted + 1) * 10 > m->capacity * 7)
    {
        int status = ((m->size + 1) * 20 > m->capacity * 7) ? umap_resize(m) : cstl_internal_umap_rehash(m, m->capacity);
        if(status != CSTL_SUCCESS) return status;
    }

    //Allocate both copies before touching the map, so a failure leaves it unchanged.
    void* key_copy = CSTL_MALLOC(k_size);
    void* value_copy = CSTL_MALLOC(v_size);
    if(!key_copy || !value_copy)
    {
        CSTL_FREE(key_copy);
        CSTL_FREE(value_copy);
        return CSTL_ERROR_ALLOC_FAIL;
    }
    memcpy(key_copy, key, k_size);
    memcpy(value_copy, value, v_size);

    //The key is absent, so the first EMPTY or DELETED bucket on its probe path is free.
    size_t index = umap_hash(key, m->key_type, m->capacity);
    while(m->buckets[index].status == CSTL_BUCKET_OCCUPIED)
    {
        index = (index + 1) % m->capacity;
    }

    if(m->buckets[index].status == CSTL_BUCKET_DELETED) m->deleted--;
    m->buckets[index].key = key_copy;
    m->buckets[index].value = value_copy;
    m->buckets[index].status = CSTL_BUCKET_OCCUPIED;
    m->size++;

    return CSTL_SUCCESS;
}

//Function to retrieve the value stored at a key. Returns NULL if the key is absent.
//Usage: int val = *(int*)umap_get(&map, &key);
static inline void* umap_get(c_umap* m, void* key)
{
    if(!m || !key || !m->buckets) return NULL;

    size_t index = cstl_internal_umap_find(m, key);
    return (index != m->capacity) ? m->buckets[index].value : NULL;
}

//Function to remove a key-value pair from the unordered_map.
//Usage: umap_remove(&map, &key);
static inline int umap_remove(c_umap* m, void* key)
{
    if(!m || !key || !m->buckets) return CSTL_ERROR_NULL_PTR;

    size_t index = cstl_internal_umap_find(m, key);
    if(index == m->capacity) return CSTL_ERROR_NOT_FOUND;

    CSTL_FREE(m->buckets[index].key);
    CSTL_FREE(m->buckets[index].value);
    m->buckets[index].key = NULL;
    m->buckets[index].value = NULL;
    m->buckets[index].status = CSTL_BUCKET_DELETED;
    m->size--;
    m->deleted++;

    return CSTL_SUCCESS;
}

//Function to return the number of key-value pairs in the map.
//Usage: size_t x = umap_size(&map);
static inline size_t umap_size(c_umap* m)
{
    return m ? m->size : 0;
}

//Function to free the memory allocated to the map, along with the key-value pairs.
//Usage: umap_free(&map);
static inline void umap_free(c_umap* m)
{
    if(!m || !m->buckets) return;

    for(size_t i = 0; i < m->capacity; i++)
    {
        if(m->buckets[i].status == CSTL_BUCKET_OCCUPIED)
        {
            CSTL_FREE(m->buckets[i].key);
            CSTL_FREE(m->buckets[i].value);
        }
    }

    CSTL_FREE(m->buckets);
    m->buckets = NULL;
    m->size = 0;
    m->deleted = 0;
    m->capacity = 0;
}

#endif
