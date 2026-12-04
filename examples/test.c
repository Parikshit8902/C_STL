#include <cstl/cstl.h>

//Walking the buckets of a set. There is no iteration API yet, so visit every bucket up to
//the set's capacity (not its size) and skip the ones that are not occupied.
int main(void)
{
    c_uset set;
    if(uset_init(&set, 10, TYPE_INT) != CSTL_SUCCESS) return 1;

    //Inserting duplicates has no effect.
    for(int round = 0; round < 2; round++)
    {
        for(int i = 0; i < 5; i++)
        {
            uset_insert(&set, &i);
        }
    }

    for(size_t i = 0; i < set.capacity; i++)
    {
        if(set.buckets[i].status == CSTL_BUCKET_OCCUPIED)
            printf("%d ", *(int*)set.buckets[i].key);
    }
    printf("\n");

    uset_free(&set);
    return 0;
}
