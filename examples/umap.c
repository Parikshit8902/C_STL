#include "cstl.h"

int main() 
{
    //1. Declaration and Initialisation.
    c_umap map;
    // Mapping 'int' IDs to 'float' scores
    umap_init(&map, 5, TYPE_INT, TYPE_FLOAT);

    printf("--- 1. Insertion & Updates ---\n");
    for (int i = 1; i <= 5; i++) 
    {
        int key = i;
        float value = i * 10.5f;
        umap_insert(&map, &key, &value);
    }

    //2. Updating key-value pair and retrieving the value present at the particular key.
    // Updating: Change ID 3 from 31.5 to 99.9
    int update_key = 3;
    float update_val = 99.9f;
    umap_insert(&map, &update_key, &update_val);
    printf("Inserted 5 items and updated key 3.\n\n");

    printf("--- 2. Retrieval ---\n");
    int test_keys[] = {1, 3, 5, 10}; // 10 does not exist
    for (int i = 0; i < 4; i++) 
    {
        float* res = (float*)umap_get(&map, &test_keys[i]);
        if (res) 
        {
            printf("Key %d: Found Value %.1f\n", test_keys[i], *res);
        } 
        else
        {
            printf("Key %d: Not Found (Correct behavior)\n", test_keys[i]);
        }
    }

    //3. Removing value at a key.
    printf("\n--- 3. Removal & Tombstone Test ---\n");
    // Removing Key 2 to see if we can still find Key 3 (which likely collided after 2)
    int remove_key = 2;
    if (umap_remove(&map, &remove_key) == CSTL_SUCCESS)
    {
        printf("Key 2 removed successfully.\n");
    }

    float* after_remove = (float*)umap_get(&map, &update_key); // Should still find Key 3
    if (after_remove) 
    {
        printf("Key 3 still accessible after Key 2 removal: %.1f\n", *after_remove);
    }

    //4. Testing the resizing factor.
    printf("\n--- 4. Resizing Test ---\n");
    printf("Initial Capacity: %zu, Current Size: %zu\n", map.capacity, umap_size(&map));
    
    // Insert many more to trigger a resize (Load Factor > 0.7)
    for (int i = 10; i < 20; i++) 
    {
        int k = i;
        float v = (float)i;
        umap_insert(&map, &k, &v);
    }
    printf("Capacity after heavy insertion: %zu, Current Size: %zu\n", map.capacity, umap_size(&map));

    //5. Cleanup
    printf("\n--- 5. Cleanup ---\n");
    umap_free(&map);
    printf("Map freed successfully.\n");

    return 0;
}