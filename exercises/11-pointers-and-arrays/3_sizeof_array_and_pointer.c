/**
 * @file 3_sizeof_array_and_pointer.c
 * @brief Lesson 11, Exercise 3: what happens, and why
 * @author dunamismax
 * @date 11-30-2026
 *
 * THE EXERCISE:
 * Print `sizeof(grades)` in `main` and `sizeof(values)` inside your `sum`
 * function. Why are they different?
 *
 * THE ANSWER:
 * In `main`, `grades` is the array itself, so `sizeof` measures all five
 * integers: 20 bytes when an int is 4 bytes. Inside `sum`, `values` is a
 * pointer, so `sizeof` measures one address: 8 bytes on a 64-bit system.
 */

#include <stdio.h>

// --- Function Prototypes ---
int sum(const int *values, int count);

int main(void)
{
    int grades[] = {85, 92, 78, 99, 67};
    int count = 5;

    printf("In main: sizeof(grades) is %zu bytes.\n", sizeof(grades));

    // Dividing by the size of one element gives the number of elements.
    // This only works where the array itself is in view, as it is here.
    printf("That is %zu bytes / %zu bytes per int = %zu elements.\n", sizeof(grades),
           sizeof(grades[0]), sizeof(grades) / sizeof(grades[0]));

    int total = sum(grades, count);
    printf("The sum of the grades is %d.\n", total);

    return 0;
}

/**
 * @brief Adds up `count` integers starting at `values`, and shows what
 *        `sizeof` sees inside a function.
 */
int sum(const int *values, int count)
{
    printf("In sum:  sizeof(values) is %zu bytes, the same as sizeof(int *), %zu.\n",
           sizeof(values), sizeof(int *));

    int total = 0;
    for (int i = 0; i < count; i++)
    {
        total += values[i];
    }
    return total;
}

/*
 * WHY THEY DIFFER
 *
 * Lesson 11 said an array's name acts as a pointer to its first element,
 * with one exception: `sizeof` still sees the whole array. That exception
 * only holds where the array was declared. The moment you pass `grades` to
 * a function, only its address travels. The function receives a pointer,
 * and a pointer's size is the size of an address, however long the array
 * it points into.
 *
 * Even writing the parameter as `int values[]` would not change this: C
 * quietly turns an array parameter into a pointer, and some compilers warn
 * that `sizeof` on it is probably a mistake.
 *
 * So a function cannot work out an array's length by itself. That is why
 * `sum` takes `count`, and why the library functions you will meet take a
 * size next to every buffer. (Strings are the exception: they carry their
 * own end, the `\0`.)
 *
 * The exact numbers depend on the machine. An int is 4 bytes everywhere
 * this course runs, and an address is 8 bytes on 64-bit systems and 4 on
 * 32-bit ones.
 *
 * HOW TO COMPILE AND RUN:
 *   cc -Wall -Wextra -std=c17 -o 3_sizeof_array_and_pointer 3_sizeof_array_and_pointer.c
 *   ./3_sizeof_array_and_pointer
 */
