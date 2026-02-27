#include "cstl.h"

int main()
{
    //Using a vector
    c_vector vec;
    vector_init(&vec, 10, TYPE_INT);

    //Pushing random values into the vector.
    int x = 10;
    push_back(&vec, &x, TYPE_INT);

    x = 12;
    push_back(&vec, &x, TYPE_INT);

    x = 3;
    push_back(&vec, &x, TYPE_INT);

    x = 2;
    push_back(&vec, &x, TYPE_INT);

    x = 1;
    push_back(&vec, &x, TYPE_INT);

    x = 14;
    push_back(&vec, &x, TYPE_INT);

    x = 4;
    push_back(&vec, &x, TYPE_INT);

    x = 6;
    push_back(&vec, &x, TYPE_INT);

    x = 11;
    push_back(&vec, &x, TYPE_INT);

    x = 19;
    push_back(&vec, &x, TYPE_INT);

    x = 15;
    push_back(&vec, &x, TYPE_INT);

    //Sorting.
    c_sort(vec.data, 0, size_of_vec(&vec)-1, size_of_vec(&vec), 0, TYPE_INT);

    //Printing the elements of the vector.
    for(int i=0;i<size_of_vec(&vec);i++)
    {
        printf("%d ", *(int*)vector_get(&vec, i));
    }
    printf("\n");

    //Cleanup
    vector_free(&vec);

    return 0;
}