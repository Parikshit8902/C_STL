#include "cstl.h"

int main()
{
    //1. Declaration and initialisation.
    c_queue q;
    queue_init(&q, 10, TYPE_INT);

    //2. Insertion
    for(int i=0;i<10;i++)
    {
        queue_push(&q, &i, TYPE_INT);
    }
    //Checking for overflow.
    int x = 11;
    queue_push(&q, &x, TYPE_INT);

    //3. Popoping elements from the queue
    while(queue_size(&q) > 0)
    {
        int a = *(int*)queue_pop(&q);
        printf("%d ", a);
    }
    printf("\n");
    //Checking for underflow.
    x = *(int*)queue_pop(&q);

    //4. Cleanup
    queue_free(&q);

    return 0;
}