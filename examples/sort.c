#include <cstl/cstl.h>

int main(void)
{
    //Using a vector
    c_vector vec;
    if(vector_init(&vec, 10, TYPE_INT) != CSTL_SUCCESS) return 1;

    //Pushing values into the vector.
    int values[] = {10, 12, 3, 2, 1, 14, 4, 6, 11, 19, 15};
    for(size_t i = 0; i < sizeof values / sizeof values[0]; i++)
    {
        vector_push_back(&vec, &values[i], TYPE_INT);
    }

    //Sorting in ascending order.
    c_sort(vec.data, 0, vector_size(&vec) - 1, vector_size(&vec), CSTL_ASC, TYPE_INT);

    //Printing the elements of the vector.
    for(size_t i = 0; i < vector_size(&vec); i++)
    {
        printf("%d ", *(int*)vector_get(&vec, i));
    }
    printf("\n");

    //Cleanup
    vector_free(&vec);

    return 0;
}
