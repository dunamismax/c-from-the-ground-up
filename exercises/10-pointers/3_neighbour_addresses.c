/**
 * @file 3_neighbour_addresses.c
 * @brief Lesson 10, Exercise 3: one possible answer
 * @author dunamismax
 * @date 11-30-2026
 *
 * THE EXERCISE:
 * Print the address of two neighbouring local variables. How far apart are
 * they? (The answer depends on your compiler; there is no single right one.)
 *
 * THE ANSWER:
 * Often `sizeof(int)` bytes (4) apart, in either order, but it is up to the
 * compiler. It may leave a gap, put them the other way round, or, with
 * optimization on, keep a variable in a register so it has no address until
 * you ask for one.
 */

#include <stdio.h>

int main(void)
{
    int first = 1;
    int second = 2;

    printf("first  = %d, stored at %p\n", first, (void *)&first);
    printf("second = %d, stored at %p\n", second, (void *)&second);

    // `sizeof` (Lesson 13 explains it in full) gives the size of a type in
    // bytes. Printed with `%zu`, as `strlen`'s result was in Lesson 9.
    printf("One int takes %zu bytes.\n", sizeof(int));

    return 0;
}

/*
 * HOW TO READ THE OUTPUT
 *
 * Addresses are printed in HEXADECIMAL (base 16): the digits run 0-9 and
 * then a-f, so `c` means 12. On one Mac (Apple Clang, arm64) the output
 * was:
 *
 *   first  = 1, stored at 0x16b7ae258
 *   second = 2, stored at 0x16b7ae254
 *   One int takes 4 bytes.
 *
 * Only the last digit differs, 8 against 4, so the two are 4 bytes apart, one int's width, and `second` sits BELOW `first`. Many
 * compilers place local variables that way, but nothing in C promises it.
 * Your addresses will differ, and will change from run to run on most
 * systems, which load programs at a random address to make attacks harder.
 *
 * WHY THE PROGRAM DOES NOT DO THE SUBTRACTION FOR YOU
 *
 * It is tempting to write `&first - &second`. C allows subtracting two
 * pointers only when both point into the SAME array (Lesson 11 shows such
 * pointers). `first` and `second` are separate variables, so the result is
 * UNDEFINED BEHAVIOR: the compiler may print anything, or assume it never
 * happens. Lesson 37 explains undefined behavior. Reading the two printed
 * addresses yourself is the safe way to answer the question.
 *
 * HOW TO COMPILE AND RUN:
 *   cc -Wall -Wextra -std=c17 -o 3_neighbour_addresses 3_neighbour_addresses.c
 *   ./3_neighbour_addresses
 */
