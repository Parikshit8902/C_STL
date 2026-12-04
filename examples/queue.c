#include <cstl/cstl.h>

int main(void)
{
    //1. Declaration and initialisation.
    c_queue q;
    if(queue_init(&q, 10, TYPE_INT) != CSTL_SUCCESS) return 1;

    //2. Insertion
    for(int i = 0; i < 10; i++)
    {
        queue_push(&q, &i, TYPE_INT);
    }
    //Checking for overflow.
    int x = 11;
    int status = queue_push(&q, &x, TYPE_INT);
    if(status != CSTL_SUCCESS) printf("Push failed: %s\n", cstl_strerror(status));

    //3. Popping elements from the queue
    while(queue_pop(&q, &x) == CSTL_SUCCESS)
    {
        printf("%d ", x);
    }
    printf("\n");

    //Checking for underflow.
    status = queue_pop(&q, &x);
    if(status != CSTL_SUCCESS) printf("Pop failed: %s\n", cstl_strerror(status));

    //4. Cleanup
    queue_free(&q);

    return 0;
}
