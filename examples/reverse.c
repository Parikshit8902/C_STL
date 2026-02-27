#include "cstl.h"

int main()
{
    //Using a vector
    c_vector vec;
    vector_init(&vec, 10, TYPE_INT);

    //Pushing elements into the vector
    for(int i=0;i<10;i++)
    {
        push_back(&vec, &i, TYPE_INT);
    }

    //Printing the elements before reversing.
    for(int i=0;i<size_of_vec(&vec);i++)
    {
        printf("%d ", *(int*)vector_get(&vec, i));
    }
    printf("\n");

    //Reversing the vector.
    c_reverse(vec.data, 0, size_of_vec(&vec)-1, 10, TYPE_INT);

    //Printing the vector after reversing.
    for(int i=0;i<size_of_vec(&vec);i++)
    {
        printf("%d ", *(int*)vector_get(&vec, i));
    }
    printf("\n");

    //Cleanup
    vector_free(&vec);

    return 0;
}