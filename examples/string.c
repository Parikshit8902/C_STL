#include "cstl.h"

int main()
{
    //Declaration and initialisation.
    c_string str = C_STRING_INIT;
    string("Hello", &str);

    //Printing the string.
    print_string(&str);

    //Inserting a value at the end of the string.
    str_add(&str, 'T');
    print_string(&str);

    //Changing the value at a specific index.
    str_val(&str, 'I', 5);
    print_string(&str);

    //Checking index out of bound condition
    str_val(&str, 'A', 6);

    //Concatenating two strings
    c_string str2 = C_STRING_INIT;
    string(" There!", &str2);
    str_concat(&str, &str2);
    print_string(&str);

    //Printing the size of the string
    printf("%d\n", strsize(&str));

    //Cleanup
    free_string(&str);

    return 0;
}