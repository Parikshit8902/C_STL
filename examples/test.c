#include "cstl.h"

int main()
{
    c_uset set;
    uset_init(&set, 10, TYPE_INT);

    for(int i=0;i<5;i++)
    {
        uset_insert(&set, &i);
    }

    for(int i=0;i<5;i++)
    {
        uset_insert(&set, &i);
    }

    for(int i=0;i<uset_size(&set);i++)
    {
        if(set.buckets[i].status == OCCUPIED)
        printf("%d ", *(int*)set.buckets[i].key);
    }

    return 0;
}