/**
 * @file 1_pointer_loop.c
 * @brief Lesson 11, Exercise 1: one possible solution
 * @author dunamismax
 * @date 11-30-2026
 *
 * THE EXERCISE:
 * Loop over `grades` with a pointer that you move with `p++` instead of an
 * index.
 */

#include <stdio.h>

int main(void)
{
    int grades[] = {85, 92, 78, 99, 67};
    int count = 5;

    // Start at the first element. The array name is its address, so no `&`.
    int *p = grades;

    printf("Grades: ");
    for (int printed = 0; printed < count; printed++)
    {
        printf("%d ", *p); // The element p points at now...
        p++;               // ...then move to the next one.
    }
    printf("\n");

    return 0;
}

/*
 * WHAT `p++` DOES
 *
 * `p++` adds 1 to the pointer, and POINTER ARITHMETIC turns that 1 into
 * "one element": the address grows by `sizeof(int)` bytes, not by one byte.
 * Each pass, `p` steps to the next grade.
 *
 * The counter still decides when to stop; it is just no longer used to find
 * the element. A string carries its own end marker, the `\0` from Lesson 9,
 * but an array of numbers does not, so here the count marks the end.
 *
 * WHERE `p` ENDS UP
 *
 * After the last pass, `p` points ONE PAST THE END of the array, at
 * `grades + 5`. C allows a pointer to be there, so the loop is fine, but
 * there is no element at that address, so `*p` must never be read once the
 * loop is over. Reading it is the kind of bug the sanitizers catch
 * (Lesson 36).
 *
 * HOW TO COMPILE AND RUN:
 *   cc -Wall -Wextra -std=c17 -o 1_pointer_loop 1_pointer_loop.c
 *   ./1_pointer_loop
 */
