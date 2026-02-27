#include "cstl.h"

int main() 
{
    //1. Declaration and Initialisation.
    c_uset set;
    // Initializing a set for characters (TYPE_CHAR)
    uset_init(&set, 8, TYPE_CHAR);

    printf("--- 1. Unique Insertion ---\n");
    char letters[] = {'A', 'B', 'C', 'A', 'D', 'B'}; 
    // Notice 'A' and 'B' are repeats
    for (int i = 0; i < 6; i++) 
    {
        int status = uset_insert(&set, &letters[i]);
        if (status == CSTL_SUCCESS) 
        {
            printf("Attempting to insert '%c'...\n", letters[i]);
            // Logic check: if size didn't increase, it was a duplicate
        }
    }
    printf("\nFinal Size: %zu (Expected: 4 - A, B, C, D)\n\n", uset_size(&set));

    //Checking if unique elements exist.
    printf("--- 2. Existence Check (Find) ---\n");
    char search_items[] = {'A', 'X', 'D', 'Z'};
    for (int i = 0; i < 4; i++) 
    {
        if (uset_find(&set, &search_items[i])) 
        {
            printf("Item '%c': Found\n", search_items[i]);
        } 
        else 
        {
            printf("Item '%c': Not Found\n", search_items[i]);
        }
    }

    //3. Removing elements from the set and re-inserting new elements.
    printf("\n--- 3. Removal & Re-insertion ---\n");
    char to_remove = 'B';
    uset_remove(&set, &to_remove);
    printf("Removed 'B'. New Size: %zu\n", uset_size(&set));

    if (!uset_find(&set, &to_remove)) 
    {
        printf("Verification: 'B' is no longer in the set.\n");
    }

    char new_item = 'E';
    uset_insert(&set, &new_item);
    printf("Inserted 'E'. Final Size: %zu\n", uset_size(&set));

    //4. Cleanup
    printf("\n--- 4. Cleanup ---\n");
    uset_free(&set);
    printf("Set memory cleared.\n");

    return 0;
}