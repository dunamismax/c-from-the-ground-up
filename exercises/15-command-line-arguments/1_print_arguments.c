/**
 * @file 1_print_arguments.c
 * @brief Lesson 15, Exercise 1: one possible solution
 * @author dunamismax
 * @date 11-30-2026
 *
 * THE EXERCISE:
 * Print every argument with its index, using a loop from 0 to `argc - 1`.
 */

#include <stdio.h>

int main(int argc, char *argv[])
{
    printf("This program got %d argument(s):\n", argc);

    // `i < argc` stops at `argc - 1`, the last valid index, just as
    // `i < count` stopped at the last element of an array in Lesson 8.
    for (int i = 0; i < argc; i++)
    {
        printf("argv[%d] = \"%s\"\n", i, argv[i]);
    }

    return 0;
}

/*
 * WHAT TO TRY
 *
 *   ./1_print_arguments
 *   ./1_print_arguments one two three
 *   ./1_print_arguments "two words" 42
 *
 * The first run prints one argument, not zero: `argv[0]` is the name the
 * program was started with, so `argc` is always at least 1.
 *
 * In the last run, the quotes make "two words" ONE argument. The SHELL
 * splits the command line at spaces and removes the quotes before your
 * program starts; `main` only ever sees the finished pieces. And `42`
 * arrives as the string "42", not a number, which is why Exercise 2 needs
 * `strtol`.
 *
 * WHY STOP AT `argc - 1`
 *
 * `argv` has one more entry after the last argument: `argv[argc]` is always
 * NULL, a marker for the end. It is not a string, so printing it with `%s`
 * is undefined behavior. A loop that runs while `i < argc` never reaches it.
 *
 * HOW TO COMPILE AND RUN:
 *   cc -Wall -Wextra -std=c17 -o 1_print_arguments 1_print_arguments.c
 *   ./1_print_arguments one two three
 */
