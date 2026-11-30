/**
 * @file 2_sum.c
 * @brief Lesson 11, Exercise 2: one possible solution
 * @author dunamismax
 * @date 11-30-2026
 *
 * THE EXERCISE:
 * Write `int sum(const int *values, int count)` and call it with `grades`.
 */

#include <stdio.h>

// --- Function Prototypes ---
int sum(const int *values, int count);

int main(void)
{
    int grades[] = {85, 92, 78, 99, 67};
    int count = 5;

    // Passing `grades` passes the address of its first element. The function
    // gets one pointer, not a copy of the five numbers.
    int total = sum(grades, count);

    printf("The sum of the grades is %d.\n", total);

    return 0;
}

/**
 * @brief Adds up `count` integers starting at `values`.
 */
int sum(const int *values, int count)
{
    int total = 0;

    for (int i = 0; i < count; i++)
    {
        // `values[i]` is `*(values + i)`: the lesson's two notations work on
        // a pointer parameter exactly as they do on the array itself.
        total += values[i];
    }

    return total;
}

/*
 * WHY `count` IS A SEPARATE PARAMETER
 *
 * Inside `sum`, `values` is only an address. Nothing in it says how many
 * integers follow, so the caller has to say. Exercise 3 shows that not even
 * `sizeof` can tell the function.
 *
 * WHAT `const` MEANS HERE
 *
 * `const int *values` is a pointer to integers that this function promises
 * NOT to change. If `sum` tried `values[0] = 0;`, the compiler would refuse
 * to build it. The promise tells the caller that their array comes back
 * untouched. Lesson 16 explains `const` in full.
 *
 * HOW TO COMPILE AND RUN:
 *   cc -Wall -Wextra -std=c17 -o 2_sum 2_sum.c
 *   ./2_sum
 */
