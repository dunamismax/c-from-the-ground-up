/**
 * @file 2_sum_arguments.c
 * @brief Lesson 15, Exercise 2: one possible solution
 * @author dunamismax
 * @date 11-30-2026
 *
 * THE EXERCISE:
 * Write a program that adds up all of its numeric arguments, rejecting any
 * that `strtol` cannot fully convert.
 */

#include <errno.h>  // errno and ERANGE: how strtol reports a number too big
#include <limits.h> // LONG_MAX and LONG_MIN: the largest and smallest long
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s <number> [number ...]\n", argv[0]);
        fprintf(stderr, "Example: %s 10 -3 25\n", argv[0]);
        return 1;
    }

    long total = 0;
    int rejected = 0; // How many arguments were not numbers we could use.

    // Start at 1: argv[0] is the program's name, not a number.
    for (int i = 1; i < argc; i++)
    {
        char *end = NULL;

        // `strtol` never sets `errno` back to 0 itself, so clear it first;
        // otherwise an old error could make a good number look bad.
        errno = 0;
        long value = strtol(argv[i], &end, 10);

        // The lesson's two checks, plus one: a number with too many digits
        // for a `long` comes back as LONG_MAX (or LONG_MIN) with `errno` set
        // to ERANGE. All of its characters were read, so `*end` is '\0' and
        // only `errno` gives it away.
        if (end == argv[i] || *end != '\0' || errno == ERANGE)
        {
            fprintf(stderr, "Skipping \"%s\": not a whole number that fits in a long.\n", argv[i]);
            rejected++;

            // CONTINUE skips the rest of this pass through the loop and goes
            // straight on to the next one: here, the next argument.
            continue;
        }

        // Adding could still go past LONG_MAX, which is undefined behavior
        // (Lesson 37). Check BEFORE adding: with a positive value, the sum is
        // too big exactly when `total > LONG_MAX - value`, and with a
        // negative one it is too small exactly when `total < LONG_MIN - value`.
        if ((value > 0 && total > LONG_MAX - value) || (value < 0 && total < LONG_MIN - value))
        {
            fprintf(stderr, "Skipping \"%s\": the total would be too big for a long.\n", argv[i]);
            rejected++;
            continue;
        }

        total += value;
    }

    printf("The total is %ld.\n", total);

    if (rejected > 0)
    {
        printf("%d argument(s) were skipped.\n", rejected);
        return 1; // Tell the shell that not everything was added.
    }

    return 0;
}

/*
 * WHAT TO TRY
 *
 *   ./2_sum_arguments 10 -3 25           The total is 32.
 *   ./2_sum_arguments 10 abc 5x 7        The total is 17, two skipped.
 *   ./2_sum_arguments 99999999999999999999
 *
 * `%ld` prints a `long`, as `%d` prints an `int`.
 *
 * WHY SKIP RATHER THAN STOP
 *
 * Either choice is reasonable. This program adds what it can, names every
 * argument it skipped on stderr, and returns 1 so a script can still tell
 * that the input was not all good. A stricter program would stop at the
 * first bad argument and print no total at all.
 *
 * Note what `strtol` accepts: a leading `+` or `-`, and spaces BEFORE the
 * number (`" 42"`), but nothing after it. `"4 2"` is rejected at the
 * space.
 *
 * HOW TO COMPILE AND RUN:
 *   cc -Wall -Wextra -std=c17 -o 2_sum_arguments 2_sum_arguments.c
 *   ./2_sum_arguments 10 -3 25
 */
