# C_STL: A Generic Header-Only Container Library, an attempt to make an STL-like library for C. 

**C_STL** is a portable, type-agnostic container library implemented in pure C (C99). It provides high-level data structures like Vectors, Hash Maps, Sets, Stacks, Queues and Strings with a focus on ease of use, memory safety, and zero-dependency integration.

---

## 🚀 The Core Philosophy: "The Datatype System"

Unlike C++, which uses templates, **C_STL** utilises a centralised `datatype` engine. When you initialise a container, you specify the type it will store. The library then handles internal memory offsets and operations to ensure **Type Safety** and **Value Semantics**.

### Supported Types:
- `TYPE_BOOL`, `TYPE_INT`, `TYPE_CHAR`
- `TYPE_FLOAT`, `TYPE_DOUBLE`
- `TYPE_SIZE` (for `size_t`)
- `TYPE_VOID_PTR` (for storing pointers to custom structs or strings)



---

## 🛠️ Installation & Setup

C_STL is a **header-only** library. You can either copy the headers into your project local directory or install them system-wide for global access.

### System-Wide Installation (Recommended)
1. **Clone the repo:** `git clone https://github.com/yourusername/C_STL.git`
2. **Move to system path:** `sudo cp -r C_STL/include/cstl /usr/local/include/`
3. **Include in your code:** `#include <cstl/cstl.h>`

For Windows, you can also directly copy the folder containing all the individual header files and paste the folder into the **include** folder of your main compiler folder.
🪟 Windows (MinGW-w64 / MSYS2)
Locate your Compiler Folder: Typically found at C:\MinGW\include or C:\msys64\mingw64\include.

Copy the Library: - Navigate to your cloned C_STL/include/ folder.

Copy the cstl folder.

Paste it directly into the compiler's include directory.

---

## 📂 Detailed API Reference

### 1. Unordered Map (`c_umap.h`)
A high-performance Hash Map using **Linear Probing** and **Tombstone Recycling**.



| Function | Description |
| :--- | :--- |
| `umap_init` | Allocates bucket array and sets key/value types. |
| `umap_insert` | Inserts or updates a key. Triggers resize at **0.7 load factor**. |
| `umap_get` | Returns a `void*` to the value. Returns `NULL` if not found. |
| `umap_remove` | Frees the key/value pair and marks the slot as `DELETED`. |

### 2. Vector (`c_vector.h`)
A dynamic array that doubles in capacity when full.



| Function | Description |
| :--- | :--- |
| `push_back` | Appends a copy of the data to the end. |
| `pop_back` | Removes the last element and returns a `void*` to it. |
| `vector_get` | $O(1)$ access via index. |
| `vector_init` | Supports an initial capacity to reduce reallocations. |

### 3. Queue (`c_queue.h`)
Implemented as a **Circular Buffer** to provide $O(1)$ Enqueue and Dequeue operations.



---

## 🧠 Memory Management Rules

To prevent memory leaks and dangling pointers, C-STL follows a strict "Local Copy" contract:

1. **Internal Allocation:** When you `push` or `insert` a value, C-STL allocates new memory and `memcpy`s your data into it. The container **owns** that specific copy.
2. **The Cleanup Rule:** Every `_init` function must eventually have a corresponding `_free` call to release the bucket array or buffer.
3. **Deep vs. Shallow:** The library performs a shallow copy of the bytes. If you store `TYPE_VOID_PTR` pointing to other `malloc`'d memory, you must free those individual pointers before calling the container's `_free` function.

---

## 🚦 Status Codes

Every function returns an `int` status code defined in `c_stl_status_codes.h`:

| Code | Description |
| :--- | :--- |
| `CSTL_SUCCESS` | Operation completed successfully. |
| `CSTL_ERROR_NULL_PTR` | A NULL pointer was passed to a function. |
| `CSTL_ERROR_ALLOC_FAIL` | Memory allocation (`malloc`/`calloc`) failed. |
| `CSTL_INDEX_OOB` | Array or String index is out of bounds. |
| `CSTL_ERROR_NOT_FOUND` | Key was not found in a Map or Set. |

---

## 📜 License

Licensed under the **MIT License**. You are free to use, modify, and distribute this library in both personal and commercial projects, provided the original copyright notice is retained.

---

## 🤝 Contributing

Contributions are what make the open-source community an amazing place to learn, inspire, and create.
1. **Fork** the Project.
2. **Create** your Feature Branch (`git checkout -b feature/NewContainer`).
3. **Commit** your Changes (`git commit -m 'Add some NewContainer'`).
4. **Push** to the Branch (`git push origin feature/NewContainer`).
5. **Open** a Pull Request.

Special interest: Optimizing the `umap_hash` function or implementing a Red-Black Tree for a sorted `c_map`.
