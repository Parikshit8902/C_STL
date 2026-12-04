#include <cstl/cstl.h>

int main(void)
{
    //1. Declaration and Initialisation.
    c_stack stack;
    if(stack_init(&stack, 10, TYPE_INT) != CSTL_SUCCESS) return 1;

    //2. Insertion
    for(int i = 0; i < 10; i++)
    {
        stack_push(&stack, &i, TYPE_INT);
    }
    //Check for overflow.
    int x = 11;
    int status = stack_push(&stack, &x, TYPE_INT);
    if(status != CSTL_SUCCESS) printf("Push failed: %s\n", cstl_strerror(status));

    //3. Checking the top of the stack.
    printf("Top: %d\n", *(int*)stack_top(&stack));

    //4. Popping elements from the stack.
    while(stack_pop(&stack, &x) == CSTL_SUCCESS)
    {
        printf("%d ", x);
    }
    printf("\n");

    //Checking for underflow.
    status = stack_pop(&stack, &x);
    if(status != CSTL_SUCCESS) printf("Pop failed: %s\n", cstl_strerror(status));

    //5. Cleanup
    stack_free(&stack);

    return 0;
}
