#include <cstl/cstl.h>

int main(void)
{
    //Declaration and initialisation.
    c_string str = C_STRING_INIT;
    if(string_init("Hello", &str) != CSTL_SUCCESS) return 1;

    //Printing the string.
    string_print(&str);

    //Inserting a value at the end of the string.
    string_add(&str, 'T');
    string_print(&str);

    //Changing the value at a specific index.
    string_set(&str, 'I', 5);
    string_print(&str);

    //Checking index out of bound condition
    int status = string_set(&str, 'A', 6);
    if(status != CSTL_SUCCESS) printf("string_set failed: %s\n", cstl_strerror(status));

    //Concatenating two strings
    c_string str2 = C_STRING_INIT;
    string_init(" There!", &str2);
    string_concat(&str, &str2);
    string_print(&str);

    //Printing the size of the string
    printf("%lu\n", (unsigned long)string_size(&str));

    //Cleanup
    string_free(&str);
    string_free(&str2);

    return 0;
}
