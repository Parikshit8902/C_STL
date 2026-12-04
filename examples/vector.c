#include <cstl/cstl.h>

int main(void)
{
    // 1. Declaration and Initialisation.
    c_vector vector;
    if(vector_init(&vector, 10, TYPE_INT) != CSTL_SUCCESS) return 1;

    // 2. Insertion.
    for(int i = 0; i < 10; i++)
    {
        vector_push_back(&vector, &i, TYPE_INT);
    }

    // 3. Printing values - vector_get().
    printf("Vector elements: ");
    for(size_t i = 0; i < vector_size(&vector); i++)
    {
        int* val = (int*)vector_get(&vector, i);
        if(val) printf("%d ", *val);
    }
    printf("\n");

    // 4. Pop and print. The popped element is copied into x.
    printf("Popped elements: ");
    int x;
    while(vector_pop_back(&vector, &x) == CSTL_SUCCESS)
    {
        printf("%d ", x);
    }
    printf("\n");

    // 5. Cleanup
    vector_free(&vector);

    return 0;
}
