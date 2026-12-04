#ifndef C_STRING
#define C_STRING

//Mutable, heap-allocated string.
//c_string s = C_STRING_INIT; - Declares an empty string (required before string_init).
//string_init("Hello", &s); - Sets the contents of the string, replacing any previous contents.
//string_print(&s); - Prints the string followed by a newline.
//string_set(&s, 'x', index); - Changes the character at index.
//string_add(&s, 'x'); - Appends a character.
//string_concat(&s1, &s2); - Appends s2 to the end of s1.
//string_size(&s); - Returns the number of characters, excluding the null terminator.
//string_free(&s); - Frees the memory allocated to the string.

typedef struct
{
    char* str;
    size_t size;
} c_string;

//First initialising the string to remove garbage values.
//Usage: c_string s = C_STRING_INIT;
#define C_STRING_INIT {NULL, 0}

//Usage: string_init("Hello", &s);
static inline int string_init(const char* input, c_string* s)
{
    if(!input || !s) return CSTL_ERROR_NULL_PTR;

    size_t len = strlen(input);
    char* buffer = (char*)CSTL_MALLOC(len + 1);
    if(!buffer) return CSTL_INIT_FAILED; //The previous contents are left untouched.
    memcpy(buffer, input, len + 1);

    if(s->str) CSTL_FREE(s->str); //Prevent memory leak when re-initialising.
    s->str = buffer;
    s->size = len;

    return CSTL_SUCCESS;
}

//Usage: string_print(&s);
static inline int string_print(c_string* s)
{
    if(!s || !s->str) return CSTL_ERROR_NULL_PTR;
    printf("%s\n", s->str);

    return CSTL_SUCCESS;
}

//Function to change a character at an index in the string.
//Usage: string_set(&s, 'x', 5);
static inline int string_set(c_string* s, const char value, size_t index)
{
    if(!s || !s->str) return CSTL_ERROR_NULL_PTR;
    if(index >= s->size) return CSTL_INDEX_OOB;

    s->str[index] = value;

    return CSTL_SUCCESS;
}

//Function to add a character at the end of the string.
//Usage: string_add(&s, 'x');
static inline int string_add(c_string* s, const char value)
{
    if(!s || !s->str) return CSTL_ERROR_NULL_PTR;
    size_t sz = s->size + 1;

    char* temp = (char*)CSTL_REALLOC(s->str, sz + 1);
    if(!temp) return CSTL_ERROR_ALLOC_FAIL;

    s->str = temp;
    s->str[s->size] = value;
    s->str[sz] = '\0';
    s->size = sz;

    return CSTL_SUCCESS;
}

//Function to concatenate two strings. The result is stored in s1.
//Usage: string_concat(&s1, &s2);
static inline int string_concat(c_string* s1, c_string* s2)
{
    if(!s1 || !s2 || !s1->str || !s2->str) return CSTL_ERROR_NULL_PTR;

    size_t s2_size = s2->size; //Read before realloc, in case s1 and s2 are the same string.
    size_t total_size = s1->size + s2_size;

    char* temp = (char*)CSTL_REALLOC(s1->str, total_size + 1);
    if(!temp) return CSTL_ERROR_ALLOC_FAIL;

    const char* src = (s2 == s1) ? temp : s2->str;
    s1->str = temp;
    memmove(s1->str + s1->size, src, s2_size);
    s1->str[total_size] = '\0';
    s1->size = total_size;

    return CSTL_SUCCESS;
}

//Function to return the number of characters in the string (excluding the null terminator).
//Usage: size_t x = string_size(&s);
static inline size_t string_size(c_string* s)
{
    return (s && s->str) ? s->size : 0;
}

//Usage: string_free(&s);
static inline void string_free(c_string* s)
{
    if(s && s->str)
    {
        CSTL_FREE(s->str);
        s->str = NULL;
        s->size = 0;
    }
}
#endif
