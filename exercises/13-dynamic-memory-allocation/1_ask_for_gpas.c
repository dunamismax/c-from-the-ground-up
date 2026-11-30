/**
 * @file 1_ask_for_gpas.c
 * @brief Lesson 13, Exercise 1: one possible solution
 * @author dunamismax
 * @date 11-30-2026
 *
 * THE EXERCISE:
 * Ask the user for each GPA instead of computing dummy values, checking every
 * `scanf`.
 */

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int num_students = 0;
    double *gpa_list = NULL;

    printf("How many student GPAs do you want to store? ");
    if (scanf("%d", &num_students) != 1 || num_students <= 0)
    {
        printf("Invalid number of students. Exiting.\n");
        return 1;
    }

    // Safe cast: `num_students` was checked to be positive (see the lesson).
    gpa_list = (double *)malloc((size_t)num_students * sizeof(double));
    if (gpa_list == NULL)
    {
        printf("Error: Memory allocation failed!\n");
        return 1;
    }

    for (int i = 0; i < num_students; i++)
    {
        double gpa = 0.0;
        printf("GPA of student %d: ", i + 1);

        if (scanf("%lf", &gpa) != 1)
        {
            // Garbage or end of input. Every return from here on must give
            // the memory back first, or it leaks.
            printf("\nThat was not a number. Exiting.\n");
            free(gpa_list);
            return 1;
        }

        // Written as "NOT (in range)" rather than "below 0 or above 4" on
        // purpose. `%lf` also accepts `nan` ("not a number"), and every
        // comparison with a NaN is false, so `gpa < 0.0 || gpa > 4.0` would
        // let it through. This form rejects it.
        if (!(gpa >= 0.0 && gpa <= 4.0))
        {
            printf("A GPA must be between 0.0 and 4.0. Exiting.\n");
            free(gpa_list);
            return 1;
        }

        gpa_list[i] = gpa;
    }

    printf("\nThe stored GPAs are:\n");
    for (int i = 0; i < num_students; i++)
    {
        printf("Student %d GPA: %.2f\n", i + 1, gpa_list[i]);
    }

    free(gpa_list);
    gpa_list = NULL;

    return 0;
}

/*
 * EVERY WAY OUT FREES THE MEMORY
 *
 * Once `malloc` has succeeded, the program owns that memory until it calls
 * `free`. Asking for input adds new ways to leave early (garbage, end of
 * input, a GPA out of range), and each of those `return 1;` lines has a
 * `free` just before it. The operating system takes everything back when a
 * program ends, so here a missing `free` would do no lasting harm, but the
 * habit matters in a function that is called again and again, and the
 * sanitizers report the leak either way (Exercise 3).
 *
 * The `gpa` variable starts at 0.0 so that it never holds garbage, even
 * though a failed `scanf` leads straight to the exit.
 *
 * Try it with `3` then `3.5 2.8 4.0`, with `2` then `abc`, and with `2`
 * then `nan`.
 *
 * HOW TO COMPILE AND RUN:
 *   cc -Wall -Wextra -std=c17 -o 1_ask_for_gpas 1_ask_for_gpas.c
 *   ./1_ask_for_gpas
 */
