#ifndef C_UMAP
#define C_UMAP

//#include "cstl.h"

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
    size_t size;
    datatype key_type;
    datatype val_type;
} c_umap;

//Unordered Map initialisation function - umap_init();
//Usage: umap_init(&umap, capacity, datatype_key, datatype_val);
static inline int umap_init(c_umap* m, size_t cap, datatype key_type, datatype val_type)
{
    if(!m) return CSTL_ERROR_NULL_PTR;
    m->capacity = (cap>0)? cap:16;

    m->size = 0;
    m->key_type = key_type;
    m->val_type = val_type;

    m->buckets = (c_umap_entry*)calloc(m->capacity, sizeof(c_umap_entry));
    if(!m->buckets) return CSTL_INIT_FAILED;

    return CSTL_SUCCESS;
}

//Hash Function
static inline size_t umap_hash(void* key, datatype type, size_t capacity)
{
    size_t hash = 5381;
    size_t key_size = _get_datatype_size(type);
    unsigned char* p = (unsigned char*)key;

    for(size_t i = 0;i < key_size;i++)
    {
        hash = ((hash << 5) + hash) + p[i];
    }

    return hash%capacity;
}

//Function that resizes the unordered_map when capacity > 70%
static inline int umap_resize(c_umap* m)
{
    if(!m) return CSTL_ERROR_NOT_FOUND;

    size_t old_cap = m->capacity;
    c_umap_entry* old_buckets = m->buckets;
    
    m->capacity = old_cap * 2; //Double the size.
    
    //Allocating the new bucket array.
    m->buckets = (c_umap_entry*)calloc(m->capacity, sizeof(c_umap_entry));

    //Restore original state if calloc fails
    if(!m->buckets)
    {
        m->buckets = old_buckets;
        m->capacity = old_cap;
        return CSTL_ERROR_ALLOC_FAIL;
    }

    m->size = 0; //Resetting the size, to be incremented during insertion.
    
    //Rehashing - Moving all the OCCUPIED entries into the new bucket array.
    for(size_t i=0;i<old_cap;i++)
    {
        if(old_buckets[i].status == OCCUPIED)
        {
            size_t index = umap_hash(old_buckets[i].key, m->key_type, m->capacity);

            while(m->buckets[index].status == OCCUPIED)
            {
                index = (index + 1) % (m->capacity);
            }

            m->buckets[index] = old_buckets[i];
            m->size++;
        }
    }

    free(old_buckets);
    return CSTL_SUCCESS;
}

//Insert function
//Usage: umap_insert(&map, &key, &value);
static inline int umap_insert(c_umap* m, void* key, void* value)
{
    if(!m || !key || !value) return CSTL_ERROR_NULL_PTR;

    //Load factor check to prevent infinite loops
    //If the map is more than 70% full, linear probing becomes very slow.
    //Therefore, resizing the map.
    if(m->size >= m->capacity * 0.7)
    {
        if(umap_resize(m) != 0) return CSTL_ERROR_ALLOC_FAIL;
    }

    size_t k_size = _get_datatype_size(m->key_type);
    size_t v_size = _get_datatype_size(m->val_type);

    size_t index = umap_hash(key, m->key_type, m->capacity);

    int first_deleted = -1;

    while(m->buckets[index].status != EMPTY)
    {
        if(m->buckets[index].status == DELETED && first_deleted == -1) 
        {
            first_deleted = (int)index;
        }
        //Check if the key already exists (to update it)
        if(m->buckets[index].status == OCCUPIED) 
        {
            if(memcmp(m->buckets[index].key, key, k_size) == 0) 
            {
                memcpy(m->buckets[index].value, value, v_size);
                return CSTL_SUCCESS;
            }
        }
        index = (index + 1) % m->capacity; //Move to the next available slot.
    }
    
    // Reuse deleted slot if found, else use the empty one
    size_t insert_idx = (first_deleted != -1) ? (size_t)first_deleted : index;

    m->buckets[insert_idx].key = malloc(k_size);
    m->buckets[insert_idx].value = malloc(v_size);
    if(!m->buckets[insert_idx].key || !m->buckets[insert_idx].value) return CSTL_ERROR_ALLOC_FAIL;

    memcpy(m->buckets[insert_idx].key, key, k_size);
    memcpy(m->buckets[insert_idx].value, value, v_size);
    m->buckets[insert_idx].status = OCCUPIED;
    m->size++;

    return CSTL_SUCCESS;
}

//Function to retrieve the value stored at a key.
//Usage: int val = *(int*)umap_get(&map, &key);
static inline void* umap_get(c_umap* m, void* key)
{
    if(!m || !key || !m->buckets) return NULL;

    size_t k_size = _get_datatype_size(m->key_type);

    size_t index = umap_hash(key, m->key_type, m->capacity); //The starting hash index.
    size_t start_index = index;

    //Probing until we find the key or an empty slot.
    while(m->buckets[index].status != EMPTY)
    {
        //If the slot is occupied, we check if the keys match
        if(m->buckets[index].status == OCCUPIED)
        {
            //If keys match, return the pointer to the value stored at the key index.
            if(memcmp(m->buckets[index].key, key, k_size) == 0)
            {
                return m->buckets[index].value;
            }
        }

        //Move to the next slot circularly.
        index = (index + 1) % m->capacity;

        //If we reach to back to the starting index, that means that we have not found the key.
        if(index == start_index) break;
    }

    return NULL;
}

//Function to remove a key-value pair from the unordered_map.
//Usage: umap_remove(&map, &key);
static inline int umap_remove(c_umap* m, void* key)
{
    if(!m || !key) return CSTL_ERROR_NULL_PTR;

    size_t k_size = _get_datatype_size(m->key_type);
    size_t index = umap_hash(key, m->key_type, m->capacity);

    size_t start = index;

    while(m->buckets[index].status != EMPTY)
    {
        if(m->buckets[index].status == OCCUPIED)
        {
            if(memcmp(m->buckets[index].key, key, k_size) == 0)
            {
                free(m->buckets[index].key);
                free(m->buckets[index].value);

                m->buckets[index].key = NULL;
                m->buckets[index].value = NULL;

                m->buckets[index].status = DELETED;
                m->size--;

                return CSTL_SUCCESS;
            }
        }
        index = (index + 1) % m->capacity;
        if(index == start) break;
    }

    return CSTL_ERROR_NOT_FOUND;
}

//Function to calculate the size of the unordered_map and return it.
//Usage int x = umap_size(&map);
static inline size_t umap_size(c_umap* m)
{
    if(!m) return 0;

    return m->size;
}

//Function to free the memory allocated to the map, along with the key-value pairs.
//Usage: umap_free(&map);
static inline void umap_free(c_umap* m)
{
    if(!m || !m->buckets) return;

    for(size_t i=0;i<m->capacity;i++)
    {
        if(m->buckets[i].status != EMPTY)
        {
            if(m->buckets[i].key)
            {
                free(m->buckets[i].key);
                m->buckets[i].key = NULL;
            }
            if(m->buckets[i].value)
            {
                free(m->buckets[i].value);
                m->buckets[i].value = NULL;
            }
        }
    }

    free(m->buckets);

    m->buckets = NULL;
    m->size = 0;
    m-> capacity = 0;
}

#endif