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

### Conventions (apply to every container)
- **Status codes:** every operation that can fail returns an `int` status code (`CSTL_SUCCESS` or a `CSTL_ERROR_*` / `CSTL_*` code, see [Status Codes](#status-codes)).
- **Pops copy out:** `*_pop` functions take an `out` pointer. The removed element is copied into it; pass `NULL` to discard it.
- **Accessors return pointers:** `vector_get`, `stack_top` and `umap_get` return a pointer into the container (or `NULL`). Like a C++ reference, it is only valid until the container is next modified.
- **Queries return values:** `*_size` returns a `size_t`, `uset_find` returns a `bool`.
- **The library never prints**, except `string_print` and `cstl_error`, which you call explicitly to print.
- **Safe cleanup:** every `*_free` is safe to call even if the matching `*_init` failed.

### 1. Vector (`c_vector.h`)
A dynamic array that doubles in capacity when full. `vector_push_back` is amortised O(1).
```c
c_vector my_vector;
```
| Function | Description | Snippet |
| :--- | :--- | :--- |
| `vector_init` | Initialises the vector (capacity 10 if 0 is given). | `vector_init(&my_vector, size, TYPE_INT)` |
| `vector_free` | Frees the memory allocated to the vector. It is the programmer's responsibility to call this function. | `vector_free(&my_vector)` |
| `vector_push_back` | Appends a copy of the value to the end. | `vector_push_back(&my_vector, &value, TYPE_INT)` |
| `vector_pop_back` | Removes the last element, copying it into `out` (or `NULL` to discard). Returns `CSTL_ERROR_EMPTY` if empty. | `int x; vector_pop_back(&my_vector, &x)` |
| `vector_get` | Returns a pointer to the element at an index, or `NULL` if out of bounds. | `int x = *(int*)vector_get(&my_vector, index)` |
| `vector_size` | Returns the number of elements. | `size_t n = vector_size(&my_vector)` |

### 2. Stack (`c_stack.h`)
A fixed-capacity stack. Push, pop and top are O(1); pushing onto a full stack returns `CSTL_ERROR_FULL`.
```c
c_stack my_stack;
```

| Function | Description | Snippet |
| :--- | :--- | :--- |
| `stack_init` | Initialises the stack (capacity 10 if 0 is given). | `stack_init(&my_stack, size, TYPE_INT)` |
| `stack_free` | Frees the memory allocated to the stack. It is the programmer's responsibility to call this function. | `stack_free(&my_stack)` |
| `stack_push` | Copies a value onto the top of the stack. | `stack_push(&my_stack, &value, TYPE_INT)` |
| `stack_pop` | Removes the top element, copying it into `out` (or `NULL` to discard). | `int x; stack_pop(&my_stack, &x)` |
| `stack_top` | Returns a pointer to the top element, or `NULL` if empty. | `int top = *(int*)stack_top(&my_stack)` |
| `stack_size` | Returns the number of elements. | `size_t n = stack_size(&my_stack)` |

### 3. Queue (`c_queue.h`)
```c
c_queue my_queue;
```
A fixed-capacity FIFO queue implemented as a **circular buffer**: push and pop are O(1). Pushing onto a full queue returns `CSTL_ERROR_FULL`.

| Function | Description | Snippet |
| :--- | :--- | :--- |
| `queue_init` | Initialises the queue (capacity 10 if 0 is given). | `queue_init(&my_queue, size, TYPE_INT)` |
| `queue_free` | Frees the memory allocated to the queue. It is the programmer's responsibility to call this function. | `queue_free(&my_queue)` |
| `queue_push` | Copies a value onto the back of the queue. | `queue_push(&my_queue, &value, TYPE_INT)` |
| `queue_pop` | Removes the front element, copying it into `out` (or `NULL` to discard). | `int x; queue_pop(&my_queue, &x)` |
| `queue_size` | Returns the number of elements. | `size_t n = queue_size(&my_queue)` |

### 4. Reverse (`c_reverse.h`)
Reverses elements `[start, end]` (inclusive) of a contiguous array in place, using a two-pointer approach.

```c
int c_reverse(void* data, size_t start, size_t end, size_t number_of_elements, datatype type);
```
Example

```c
c_vector vector;
vector_init(&vector, 10, TYPE_INT);

//Pushing 10 elements into the vector

//Reversing
c_reverse(vector.data, 0, vector_size(&vector) - 1, vector_size(&vector), TYPE_INT);
```

### 5. Sort (`c_sort.h`)
Sorts elements `[start, end]` (inclusive) of a contiguous array in place using quicksort with a median-of-three pivot.
- O(n log n) on random, already-sorted, reverse-sorted and all-equal input; recursion depth is bounded by about log2(n).
- The sort is **not stable**.
- Flags: `CSTL_ASC` for ascending order, `CSTL_DESC` for descending order.
- `TYPE_VOID_PTR` has no defined ordering and returns `CSTL_ERROR_TYPE_MISMATCH`.

```c
int c_sort(void* data, size_t start, size_t end, size_t number_of_elements, int flg, datatype type);
```
Example

```c
c_vector vector;
vector_init(&vector, 10, TYPE_INT);

//Pushing 10 elements into the vector

//Sorting in ascending order
c_sort(vector.data, 0, vector_size(&vector) - 1, vector_size(&vector), CSTL_ASC, TYPE_INT);
```

### 6. String (`c_string.h`)
Mutable string implementation.

Initialisation - it is the programmer's responsibility to do this step, as it ensures that the string does not contain garbage values.
```c
c_string my_string = C_STRING_INIT;
```

| Function | Description | Snippet |
| :--- | :--- | :--- |
| `string_init` | Sets the contents of the string, replacing any previous contents. | `string_init("Hello", &my_string)` |
| `string_print` | Prints the contents of the string followed by a newline. | `string_print(&my_string)` |
| `string_set` | Changes the character at the specified index. | `string_set(&my_string, value, index)` |
| `string_add` | Appends a character at the end of the string. | `string_add(&my_string, value)` |
| `string_concat` | Appends the second string to the first (the strings may be the same). | `string_concat(&my_string_1, &my_string_2)` |
| `string_size` | Returns the number of characters, excluding the null terminator. | `size_t n = string_size(&my_string)` |
| `string_free` | Frees the memory allocated to the string. It is the programmer's responsibility to call this function. | `string_free(&my_string)` |


### 7. Unordered Map (`c_umap.h`)
Unordered map using open addressing with linear probing. Insert, get and remove are O(1) on average. 'Buckets' store the key-value pairs, along with their status:
- `CSTL_BUCKET_OCCUPIED`: the slot holds a key-value pair.
- `CSTL_BUCKET_EMPTY`: the slot has never been used.
- `CSTL_BUCKET_DELETED`: the slot held a pair that was removed (a "tombstone").

Occupied plus deleted slots never exceed 70% of the capacity: the map doubles in size when it is genuinely full, and otherwise rehashes in place to clear tombstones. Pointers returned by `umap_get` stay valid until that key is removed or the map is freed.
```c
c_umap my_map;
```
| Function | Description | Snippet |
| :--- | :--- | :--- |
| `umap_init` | Initialises the map (capacity 16 if 0 is given). | `umap_init(&my_map, 10, TYPE_INT, TYPE_INT); //Datatypes of key and value` |
| `umap_hash` | Hash function (djb2 over the key's bytes). | (called internally) |
| `umap_resize` | Doubles the capacity and rehashes every entry. | (called internally) |
| `umap_insert` | Adds a key-value pair, or updates the value if the key exists. | `umap_insert(&my_map, &key, &value)` |
| `umap_get` | Returns a pointer to the value stored at a key, or `NULL`. | `int x = *(int*)umap_get(&my_map, &key)` |
| `umap_remove` | Removes a key-value pair. Returns `CSTL_ERROR_NOT_FOUND` if the key is absent. | `umap_remove(&my_map, &key)` |
| `umap_size` | Returns the number of key-value pairs. | `size_t n = umap_size(&my_map)` |
| `umap_free` | Frees the map and every key and value it owns. | `umap_free(&my_map)` |

### 8. Unordered Set (`c_uset.h`)
Unordered set using the same open-addressing scheme and load-factor rules as the map.
```c
c_uset my_set;
```
| Function | Description | Snippet |
| :--- | :--- | :--- |
| `uset_init` | Initialises the set (capacity 16 if 0 is given). | `uset_init(&my_set, 10, TYPE_INT); //Datatype of the keys` |
| `uset_hash` | Hash function (djb2 over the key's bytes). | (called internally) |
| `uset_resize` | Doubles the capacity and rehashes every key. | (called internally) |
| `uset_insert` | Inserts the key if it is not already present (inserting a duplicate succeeds and changes nothing). | `uset_insert(&my_set, &value)` |
| `uset_find` | Returns `true` if the key is present. | `uset_find(&my_set, &value)` |
| `uset_remove` | Removes the key. Returns `CSTL_ERROR_NOT_FOUND` if absent. | `uset_remove(&my_set, &value)` |
| `uset_size` | Returns the number of keys. | `size_t n = uset_size(&my_set)` |
| `uset_free` | Frees the set and every key it owns. | `uset_free(&my_set)` |

There is no iteration API yet. To visit every key, walk `set.buckets[0 .. set.capacity - 1]` (capacity, not size) and skip buckets whose status is not `CSTL_BUCKET_OCCUPIED`; see `examples/test.c`.

---

## Memory Management Rules

To prevent memory leaks and dangling pointers, C-STL follows a strict "Local Copy" contract:

1. **Internal Allocation:** When you `push` or `insert` a value, C-STL allocates memory and `memcpy`s your data into it. The container **owns** that copy.
2. **The Cleanup Rule:** Every `init` function must eventually have a corresponding `free` call to release the bucket or buffer.
3. **Deep vs. Shallow:** The library performs a shallow copy of the bytes. If you store `TYPE_VOID_PTR` pointing to other `malloc`'d memory, you must free those individual pointers before calling the container's `free` function.
4. **Failures leave containers unchanged:** if an operation fails (for example, an allocation fails during a push or insert), the container keeps its previous contents and stays usable.
5. **Custom allocators:** every allocation goes through `CSTL_MALLOC`, `CSTL_CALLOC`, `CSTL_REALLOC` and `CSTL_FREE`. Define all four before including `cstl.h` to use your own allocator.

---

## Status Codes

Every operation that can fail returns an `int` status code defined in `c_stl_status_codes.h`. `cstl_strerror(code)` returns a message for a code, and `cstl_error(code)` prints it.

```c
int status = uset_insert(&set, &val);
if (status != CSTL_SUCCESS)
{
    fprintf(stderr, "insert failed: %s\n", cstl_strerror(status));
}
```

| Code | Description |
| :--- | :--- |
| `CSTL_SUCCESS` | Operation completed successfully. |
| `CSTL_ERROR_TYPE_MISMATCH` | The datatype differs from the one the container was initialised with, or the datatype is not supported by the operation. |
| `CSTL_ERROR_ALLOC_FAIL` | Memory allocation (`malloc`/`calloc`/`realloc`) failed. |
| `CSTL_ERROR_EMPTY` | The container is empty. |
| `CSTL_ERROR_FULL` | The container is full. |
| `CSTL_ERROR_NULL_PTR` | A pointer argument was `NULL`, or the container was not initialised. |
| `CSTL_ERROR_NOT_FOUND` | Key was not found in a Map or Set. |
| `CSTL_INIT_FAILED` | Container initialisation failed. |
| `CSTL_INDEX_OOB` | Container index is out of bounds. |

---

## Building the tests

```bash
make test                          # GCC/Clang with -std=c99 -Wall -Wextra -pedantic -Werror
make test CC=clang SANITIZE=1      # adds AddressSanitizer + UndefinedBehaviorSanitizer
make examples                      # compiles every example
```
CI runs the tests on GCC, Clang (with and without sanitizers) and MSVC.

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
