/* Problem 8: user code that defines common names must still compile alongside C_STL.
   Before the rename, every one of these collided with a library definition. */
#include <cstl/cstl.h>

int EMPTY = 0, OCCUPIED = 1, DELETED = 2;
int ASC = 0, DESC = 1;
static int push_back(int x) { return x; }
static int pop_back(int x) { return x; }
static int string(int x) { return x; }
static int partition(int x) { return x; }
static int quick_sort(int x) { return x; }
static int compare_values(int x) { return x; }
static int cstl_swap(int x) { return x; }
static int size_of_vec(int x) { return x; }

int main(void)
{
    int sum = push_back(1) + pop_back(1) + string(1) + partition(1) + quick_sort(1)
            + compare_values(1) + cstl_swap(1) + size_of_vec(1) + EMPTY + OCCUPIED + DELETED + ASC + DESC;
    return sum == 12 ? 0 : 1;
}
