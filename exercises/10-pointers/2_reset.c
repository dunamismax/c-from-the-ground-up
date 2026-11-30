/**
 * @file 2_reset.c
 * @brief Lesson 10, Exercise 2: one possible solution
 * @author dunamismax
 * @date 11-30-2026
 *
 * THE EXERCISE:
 * Write `void reset(int *value)` that sets the pointed-to integer to 0, and
 * call it on `score`.
 */

#include <stdio.h>

// --- Function Prototypes ---
void reset(int *value);

int main(void)
{
    int score = 94;

    printf("Before reset: score is %d\n", score);

    // `reset` needs to know WHERE `score` lives, not what it holds, so we
    // pass its address with `&`.
    reset(&score);

    printf("After reset:  score is %d\n", score);

    return 0;
}

/**
 * @brief Sets the integer that `value` points to to 0.
 */
void reset(int *value)
{
    // `value` is a copy of the address, but a copy of an address still
    // leads to the same place. Writing through it changes the caller's
    // variable.
    *value = 0;
}

/*
 * WHY A POINTER IS NEEDED
 *
 * C passes arguments BY VALUE: a function gets a copy of each argument, in
 * its own parameter variable (the parameters of Lesson 7). Had we written `void reset(int value)` and set `value = 0;`, only the
 * copy would change, and `score` would still be 94 afterwards.
 *
 * With a pointer, the copy that the function gets is the ADDRESS of `score`.
 * Dereferencing it (`*value`) reaches the original variable. This is how
 * `scanf("%d", &number)` has been filling in your variables since Lesson 3:
 * you hand it an address and it writes there.
 *
 * HOW TO COMPILE AND RUN:
 *   cc -Wall -Wextra -std=c17 -o 2_reset 2_reset.c
 *   ./2_reset
 */
