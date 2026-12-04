#include <cstl/cstl.h>

int main(void)
{
    //Using a vector
    c_vector vec;
    if(vector_init(&vec, 10, TYPE_INT) != CSTL_SUCCESS) return 1;

    //Pushing elements into the vector
    for(int i = 0; i < 10; i++)
    {
        vector_push_back(&vec, &i, TYPE_INT);
    }

    //Printing the elements before reversing.
    for(size_t i = 0; i < vector_size(&vec); i++)
    {
        printf("%d ", *(int*)vector_get(&vec, i));
    }
    printf("\n");

    //Reversing the vector.
    c_reverse(vec.data, 0, vector_size(&vec) - 1, vector_size(&vec), TYPE_INT);

    //Printing the vector after reversing.
    for(size_t i = 0; i < vector_size(&vec); i++)
    {
        printf("%d ", *(int*)vector_get(&vec, i));
    }
    printf("\n");

    //Cleanup
    vector_free(&vec);

    return 0;
}
