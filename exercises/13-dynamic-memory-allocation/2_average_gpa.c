/**
 * @file 2_average_gpa.c
 * @brief Lesson 13, Exercise 2: one possible solution
 * @author dunamismax
 * @date 11-30-2026
 *
 * THE EXERCISE:
 * Print the average of the stored GPAs before freeing the memory.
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

    // The lesson's dummy values: 2.50, 2.70, 2.90, ...
    for (int i = 0; i < num_students; i++)
    {
        gpa_list[i] = 2.5 + (i * 0.2);
    }

    // Add them up and print them in the same pass.
    double total = 0.0;
    printf("The stored GPAs are:\n");
    for (int i = 0; i < num_students; i++)
    {
        printf("Student %d GPA: %.2f\n", i + 1, gpa_list[i]);
        total += gpa_list[i];
    }

    // `total` is a double, so this is a real division, not an integer one
    // (Lesson 4). `num_students` is at least 1, so it never divides by zero.
    printf("Average GPA: %.2f\n", total / num_students);

    // Only now, with the last use of the data done, is it safe to free.
    free(gpa_list);
    gpa_list = NULL;

    return 0;
}

/*
 * WHY "BEFORE FREEING"
 *
 * After `free(gpa_list)` the memory belongs to the system again. Reading
 * `gpa_list[0]` after that is a USE AFTER FREE: it might print the right
 * number, a wrong one, or crash, and which one can change from run to run.
 * So all the work with the data, the average included, comes first, and
 * `free` comes last.
 *
 * Setting the pointer to NULL afterwards turns an accidental later use into
 * a clear crash instead of a silent wrong answer.
 *
 * With 3 students the GPAs are 2.50, 2.70 and 2.90, and the average is
 * 8.10 / 3 = 2.70.
 *
 * HOW TO COMPILE AND RUN:
 *   cc -Wall -Wextra -std=c17 -o 2_average_gpa 2_average_gpa.c
 *   ./2_average_gpa
 */
