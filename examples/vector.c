#include <cstl/cstl.h>

int main()
{
    // 1. Declaration and Initialisation.
    c_vector vector;
    vector_init(&vector, 10, TYPE_INT);

    // 2. Insertion.
    for(int i = 0; i < 10; i++) 
    {
        push_back(&vector, &i, TYPE_INT);
    }

    // 3. Printing values - vector_get().
    printf("Vector elements: ");
    for(size_t i = 0; i < size_of_vec(&vector); i++)
    {
        // Pass 'i', not '&i'
        int* val = (int*)vector_get(&vector, i); 
        if(val) printf("%d ", *val);
    }
    printf("\n");

    // 4. Pop and print
    printf("Popped elements: ");
    while(size_of_vec(&vector) > 0)
    {
        void* ptr = pop_back(&vector);
        if(ptr) {
            int x = *(int*)ptr;
            printf("%d ", x);
        }
    }
    printf("\n");

    // 5. Cleanup
    vector_free(&vector);

    return 0;
}