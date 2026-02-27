#ifndef C_STRING
#define C_STRING

//#include "cstl.h"

//c_string s;
typedef struct 
{
    char* str;
    size_t size;
} c_string;

//First initialising the string to remove garbage values.
//Usage: c_string s = C_STRING_INIT;
#define C_STRING_INIT {NULL, 0}

//Usage: string("Hello", &s);
static inline int string(const char* input, c_string* s)
{
    if(!input || !s) return CSTL_ERROR_NULL_PTR;
    if(s->str) 
    {
        free(s->str); //Prevent memory leak and over-writing.
        s->str = NULL;
    }

    s->size = strlen(input);
    s->str = (char*)malloc(s->size + 1);
    if(!s->str) return CSTL_INIT_FAILED;
    strcpy(s->str, input);

    return CSTL_SUCCESS;
}

//Usage: print_string(&s);
static inline int print_string(c_string* s)
{
    if(!s || !s->str) return CSTL_ERROR_NOT_FOUND;
    printf("%s\n", s->str);

    return CSTL_SUCCESS;
}

//Function to change a character at an index in the string.
//Usage: str_val(&s, 'x', 5);
static inline int str_val(c_string* s, const char value, size_t index)
{
    if(!s || !s->str) return CSTL_ERROR_NULL_PTR;

    if(index >= s->size) 
    {
        printf("Index out of bound.\n");
        return CSTL_INDEX_OOB;
    }

    s->str[index] = value;

    return CSTL_SUCCESS;
}

//Function to add a character at the end of the string.
//Usage: str_add(&s, 'x');
static inline int str_add(c_string*s, const char value)
{
    if(!s || !s->str) return CSTL_ERROR_NOT_FOUND;
    size_t sz = s->size + 1;

    char* temp = (char*)realloc(s->str, sz + 1);
    if(!temp) return CSTL_ERROR_ALLOC_FAIL;

    s->str = temp;
    s->str[s->size] = value;
    s->str[sz] = '\0';
    s->size = sz;

    return CSTL_SUCCESS;
}

//Function to concatenate two strings.
//Usage: str_concat(&s1, &s2);
static inline int str_concat(c_string* s1, c_string* s2)
{
    if(!s1 || !s2 || !s1->str || !s2->str) return CSTL_ERROR_NOT_FOUND;

    size_t total_size = s1->size + s2->size;

    char* temp = (char*)realloc(s1->str, total_size+1);
    if(!temp) return CSTL_ERROR_ALLOC_FAIL;

    s1->str = temp;
    memcpy(s1->str + s1->size, s2->str, s2->size + 1);
    s1->size = total_size;

    return CSTL_SUCCESS;
} 

//Function to return the size of the string (including spaces and the null terminator).
//Usage: int x = strsize(&s);
static inline size_t strsize(c_string* s)
{
    return (s && s->str) ? s->size : 0;
}

//Usage: free_string(&s);
static inline void free_string(c_string* s)
{
    if(s && s->str)
    {
        free(s->str);
        s->str = NULL;
        s->size = 0;
    }
}
#endif