/**
 * @file 1_double_pointer.c
 * @brief Lesson 10, Exercise 1: one possible solution
 * @author dunamismax
 * @date 11-30-2026
 *
 * THE EXERCISE:
 * Declare a `double` and a pointer to it, change the value through the
 * pointer, and print both the variable and the pointer.
 */

#include <stdio.h>

int main(void)
{
    double temperature = 21.5;

    // The pointer's type must match what it points to: a `double *` holds
    // the address of a `double`. Start at NULL, as the lesson does, and point
    // it at `temperature` once that variable exists.
    double *p_temperature = NULL;
    p_temperature = &temperature;

    printf("Before: temperature is %.1f\n", temperature);

    // Write through the pointer. `*p_temperature` means "the double at the
    // address in p_temperature", which is `temperature` itself.
    *p_temperature = 25.5;

    // Print the variable, then the pointer in both of its forms: the address
    // it holds (`%p`, with the `(void *)` cast the lesson uses) and the value
    // at that address (`*p_temperature`, printed with `%f` because it is a
    // double).
    printf("After:  temperature is %.1f\n", temperature);
    printf("p_temperature holds the address %p\n", (void *)p_temperature);
    printf("&temperature is the address     %p\n", (void *)&temperature);
    printf("*p_temperature is %.1f\n", *p_temperature);

    return 0;
}

/*
 * WHAT TO NOTICE
 *
 * The program never assigns to `temperature` after the first line, yet it
 * prints 25.5: the change went through the pointer. The two addresses are
 * the same, because the pointer holds `temperature`'s address.
 *
 * A pointer to a double works exactly like the lesson's pointer to an int.
 * Only the types change: `double *` instead of `int *`, and `%f` instead of
 * `%d` when you print the value it points to.
 *
 * HOW TO COMPILE AND RUN:
 *   cc -Wall -Wextra -std=c17 -o 1_double_pointer 1_double_pointer.c
 *   ./1_double_pointer
 */
