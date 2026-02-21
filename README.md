# C-STL: A Generic Header-Only Container Library for C

**C-STL** is a lightweight, efficient, and type-agnostic container library for C (C99 and later). It brings the power of C++ Standard Template Library (STL) features—such as Vectors, Stacks, Queues, Hash Maps, and Sets—to pure C, using a unified `void*` pointer system and explicit type tracking.

---

## 🚀 Key Features

* **Header-Only:** No compilation required. Just drop the files into your project or system path.
* **Generic Containers:** Store any data type (primitives or structs) using a centralized `datatype` system.
* **Memory Safe:** Built-in bounds checking, load-factor-based rehashing, and consistent error handling.
* **Efficient Algorithms:** Includes generic Quicksort and Array Reversal.
* **Tombstone Management:** High-performance `umap` and `uset` using linear probing with `DELETED` status recycling.

---

## 📂 Library Components

| Component | Header | Description |
| :--- | :--- | :--- |
| **Vector** | `c_vector.h` | Dynamic array with automatic resizing. |
| **Stack** | `c_stack.h` | Fixed-size LIFO (Last-In-First-Out) container. |
| **Queue** | `c_queue.h` | Circular buffer FIFO (First-In-First-Out) container. |
| **String** | `c_string.h` | Dynamic string management with safe concatenation. |
| **Unordered Map** | `c_umap.h` | Key-Value Hash Map with linear probing. |
| **Unordered Set** | `c_uset.h` | Unique-Key Hash Set. |
| **Algorithms** | `c_sort.h`, `c_reverse.h` | Generic Quicksort and Array Reversal. |

---

## 🛠️ Installation (System Path Method)

To use C-STL globally in any project using `#include <cstl/cstl.h>`:

1. **Clone the repository:**
   ```bash
   git clone [https://github.com/yourusername/C_STL.git](https://github.com/yourusername/C_STL.git)
