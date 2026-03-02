# C_STL: A Generic Header-Only Container Library, an attempt to make an STL-like library for C. 

**C_STL** is a portable container library implemented in pure C (C99). It provides high-level data structures like Vectors, Hash Maps, Sets, Stacks, Queues and Strings with a focus on ease of use, memory safety, and zero-dependency integration.

---

## The "Datatype" System

Unlike C++, which uses templates, **C_STL** utilises a centralised `datatype` engine. When you initialise a container, you specify the type it will store. The library then handles internal memory offsets and operations to ensure **Type Safety** and **Value Semantics**.

### Supported Types:
- `TYPE_BOOL`, `TYPE_INT`, `TYPE_CHAR`
- `TYPE_FLOAT`, `TYPE_DOUBLE`
- `TYPE_SIZE` (for `size_t`)
- `TYPE_VOID_PTR` (for storing pointers to custom structs or strings)



---

## Installation & Setup

C_STL is a **header-only** library. You can either copy the headers into your project's local directory or install them system-wide for global access.

#### For Linux (Debian, Ubuntu, etc.) & MacOS
Open your terminal and run the following commands:

```bash
# Clone the repository
git clone https://github.com/Parikshit8902/C_STL.git

# Create a central directory in the local include path
sudo mkdir -p /usr/local/include/cstl

# Move all headers to the system path
sudo cp C_STL/cstl/*.h /usr/local/include/cstl/

```

For Windows (MinGW-w64 / MSYS2)
1. Locate your Compiler Folder: Typically found at C:\MinGW\include or C:\msys64\mingw64\include.

2. Copy the Library: - Navigate to your cloned C_STL/ folder.

3. Copy the 'cstl' folder.

4. Paste it directly into your compiler's include directory.

You can then use the library in your code as below:
```bash
#include <cstl/cstl.h>
```

## Detailed API Reference

### 1. Vector (`c_vector.h`)
A dynamic array that doubles in capacity when full.
```bash
c_vector my_vector;
```
| Function | Description | Snippet |
| :--- | :--- | :--- |
| `vector_init` | Initialises the vector. | vector_init(&my_vector, size, TYPE_INT) |
| `vector_free` | Frees the allocated memory to the vector (it is the programmer's responsibility to call this function. | vector_free(&my_vector) |
| `push_back` | Appends a copy of the data to the end. | push_back(&my_vector, &value, TYPE_INT) |
| `pop_back` | Removes the last element and returns a `void*` to it. Type-casting should be done at the programmer's end. | int x = * (int*)pop_Back(&my_vector) |
| `vector_get` | Access to vector elements via index. | printf("%d\n", * (int*)vector_get(&my_vector, index) |
| `size_of_vec` | Returns the size of the vector. | printf("%d", size_of_vec(&my_vector)) |

### 2. Stack (`c_stack.h`)
Implementation of a fixed-sized stack.
```bash
c_stack my_stack;
```

| Function | Description | Snippet |
| :--- | :--- | :--- |
| `stack_init` | Initialises the stack. | stack_init(&my_stack, size, TYPE_INT) |
| `stack_free` | Frees the allocated memory to the stack (it is the programmer's responsibility to call this function. | stack_free(&my_stack) |
| `stack_push` | Adds an element to the top of the stack. | stack_push(&my_stack, &value, TYPE_INT) |
| `stack_pop` | Removes the element at the top of the stack and returns a `void*` to it. Type-casting should be done at the programmer's end. | int x = * (int*) stack_pop(&my_stack) |
| `stack_top` | Returns a `void*` to the top-element of the stack. Type-casting should be done at the programmer's end. | int top = * (int*) stack_top(&my_stack) |
| `stack_size` | Returns the size of the stack. | printf("%d\n", stack_size(&my_stack)) |

### 3. Queue (`c_queue.h`)
```bash
c_queue my_queue;
```
Implemented as a **Circular Buffer** to provide $O(1)$ Enqueue and Dequeue operations.

| Function | Description | Snippet |
| :--- | :--- | :--- |
| `queue_init` | Initialises the queue. | queue_init(&my_queue, size, TYPE_INT) |
| `queue_free` | Frees the allocated memory to the queue (it is the programmer's responsibility to call this function. | queue_free(&my_queue) |
| `queue_push` | Adds an element to the back of the queue. | queue_push(&my_queue, &value, TYPE_INT) |
| `queue_pop` | Removes the element at the front of the queue and returns a `void*` to it. Type-casting should be done at the programmer's end. | int x = * (int*) queue_pop(&my_queue) |
| `queue_size` | Returns the size of the queue. | printf("%d\n", queue_size(&my_queue));

### 4. Reverse (`c_reverse.h`)
Reverses the contents of the container using a two-pointer approach.

```bash
static inline int c_reverse(void* data, size_t start, size_t end, size_t size_of_structure, datatype type)
```
Example

```bash
c_vector vector;
vector_init(&vector, 10, TYPE_INT);

//Pushing 10 elements into the vector

//Reversing
c_reverse(vector.data, 0, size_of_vec(&vector)-1, size_of_vec(&vector), TYPE_INT);
```

### 5. Sort (`c_sort.h`)
Sort the contents of the container using the Quicksort algorithm.
Flags: 0 for ascending order, 1 for descending order.

```bash
static inline int c_sort(void* data, size_t start, size_t end, size_t size_of_structure, int flg, datatype type)
```
Example

```bash
c_vector vector;
vector_init(&vector, 10, TYPE_INT);

//Pushing 10 elements into the vector

//Sorting in ascending order
c_sort(vector.data, 0, size_of_vec(&vector)-1, size_of_vec(&vector), 0, TYPE_INT);
```

### 6. String (`c_string.h`)
Mutable String implementation.

Initialisation - It is the programmer's responsibility to do this step, as it ensures that the string doesnot contain garbage values.
```bash
c_string my_string = C_STRING_INIT;
```

| Function | Description | Snippet |
| :--- | :--- | :--- |
| `string` | Initialises the string. | string("Hello", &my_string) |
| `print_string` | Prints the contents of the string. | print_string(&my_string) |
| `str_val` | Used to change a character at the specified index. | str_val(&my_string, value, index) |
| `str_add` | Appends a character at the end of the string. | stradd(&mystring, value) |
| `str_concat` | Appends two strings and stores the resultant string in the first string. | str_concat(&my_string_1, &my_string_2) |
| `strsize` | Returns the size of the string. | printf("%d\n", strsize(&my_string) |
| `free_string` | Frees the memory allocated to the string. It is the programmer's responsibility to call this function. | free_string(&my_string) |


### 7. Unordered Map (`c_umap.h`)
Unordered Map implementation using linear probing technique for collision avoidance. Map resizes to twice its original capacity once it reaches 70% of its capacity. 'Buckets' store the key-value pairs, along with their status:
OCCUPIED: The slot is already occupied, finds the next available slot.
EMPTY: The slot is empty.
DELETED: The slot was previously occupied, but the value has been removed - a special kind of EMPTY slot.
```bash
c_umap my_map;
```
| Function | Description | Snippet |
| :--- | :--- | :--- |
| `umap_init` | Initialises the umap. | umap_init(&my_map, 10, TYPE_INT, TYPE_INT); //Specifying datatype of key and value |
| `umap_hash` | Hash function using linear probing. | (called internally) |
| `umap_resize` | Doubles the size of the umap when it reaches 70% of its original capacity. | (called internally) |
| `umap_insert` | Adds a key-value pair. Updates the status of the bucket to OCCUPIED. | umap_insert(&my_map, &key, &value) |
| `umap_get` | Used to retrieve the value stored at the key specified in the function. | int x = * (int*)umap_get(&my_map, &key) |
| `umap_remove` | Returns the size of the umap. Updates the status of the bucket to DELETED. | printf("%d\n", umap_size(&my_map) |
| `umap_size` | Returns the size of the umap. | printf("%d\n", umap_size(&my_map) |
| `umap_free` | Frees the memory allocated to the umap. | umap_free(&my_map) |

### 8. Unordered Set (`c_uset.h`)
Unordered Set implementation using linear probing technique for collision avoidance. Set resizes to twice its original capacity once it reaches 70% of its capacity. 'Buckets' store the key-value pairs, along with their status:
OCCUPIED: The slot is already occupied, finds the next available slot.
EMPTY: The slot is empty.
DELETED: The slot was previously occupied, but the value has been removed - a special kind of EMPTY slot.
```bash
c_uset my_set;
```
| Function | Description | Snippet |
| :--- | :--- | :--- |
| `uset_init` | Initialises the set. | uset_init(&my_map, 10, TYPE_INT); //Specifying datatype of value |
| `uset_hash` | Hash function using linear probing. | (called internally) |
| `uset_resize` | Doubles the size of the uset when it reaches 70% of its original capacity. | (called internally) |
| `uset_insert` | First checks if the value is already present, if not, then inserts it into the set. Updates the status of the bucket to OCCUPIED. | uset_insert(&my_map, &value) |
| `uset_find` | Used to check if the value is present in the set. | uset_find(&my_set, &value) |
| `uset_remove` | Removes the value from the set (if present). Updates the status of the bucket to DELETED. | uset_remove(&my_set, &value) |
| `uset_size` | Returns the size of the uset. | printf("%d\n", uset_size(&my_set) |
| `uset_free` | Frees the memory allocated to the umap. | uset_free(&my_set) |

---

## Memory Management Rules

To prevent memory leaks and dangling pointers, C-STL follows a strict "Local Copy" contract:

1. **Internal Allocation:** When you `push` or `insert` a value, C-STL allocates new memory and `memcpy`s your data into it. The container **owns** that specific copy.
2. **The Cleanup Rule:** Every `init` function must eventually have a corresponding `free` call to release the bucket or buffer.
3. **Deep vs. Shallow:** The library performs a shallow copy of the bytes. If you store `TYPE_VOID_PTR` pointing to other `malloc`'d memory, you must free those individual pointers before calling the container's `free` function.

---

## Status Codes

Every function returns an `int` status code defined in `c_stl_status_codes.h`:

| Code | Description |
| :--- | :--- |
| `CSTL_SUCCESS` | Operation completed successfully. |
| `CSTL_ERROR_TYPE_MISMATCH` | The datatype is different from the one during initialisation of the container. |
| `CSTL_ERROR_ALLOC_FAIL` | Memory allocation (`malloc`/`calloc`) failed. |
| `CSTL_ERROR_EMPTY` | The container is empty. |
| `CSTL_ERROR_FULL` | The container is full. |
| `CSTL_ERROR_NULL_PTR` | The value points to a null pointer. |
| `CSTL_ERROR_NOT_FOUND` | Key was not found in a Map or Set. |
| `CSTL_INIT_FAILED` | Container initialisation failed. |
| `CSTL_INDEX_OOB` | Container index is out of bounds. |


---

## License

Licensed under the **MIT License**. You are free to use, modify, and distribute this library. This is a hobby project and there is no guarantee on any part or whole of this software.
---

## Contributing

Contributions are what make the open-source community an amazing place to learn, inspire, and create.
1. **Fork** the Project.
2. **Create** your Feature Branch (`git checkout -b feature/NewContainer`).
3. **Commit** your Changes (`git commit -m 'Add some NewContainer'`).
4. **Push** to the Branch (`git push origin feature/NewContainer`).
5. **Open** a Pull Request.
