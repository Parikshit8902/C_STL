#include "cstl.h"

int main()
{
    //1. Declaration and Initialisation.
    c_stack stack;
    stack_init(&stack, 10, TYPE_INT);

    //2. Insertion
    for(int i=0;i<10;i++)
    {
        stack_push(&stack, &i, TYPE_INT);
    }
    //Check for overflow.
    int x = 11;
    stack_push(&stack, &x, TYPE_INT);
    
    //3. Checking the top of the stack.
    x = *(int*) stack_top(&stack);
    printf("%d\n", x);

    //4. Popping elements from the stack.
    while(stack_size(&stack))
    {
        int a = *(int*)stack_top(&stack);
        printf("%d ", a);
        stack_pop(&stack);
    }
    printf("\n");

    //Checking for underflow.
    stack_pop(&stack);

    //5. Cleanup
    stack_free(&stack);

    return 0;
}