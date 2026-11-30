/**
 * @file 3_which_check.c
 * @brief Lesson 15, Exercise 3: what happens, and why
 * @author dunamismax
 * @date 11-30-2026
 *
 * THE EXERCISE:
 * Try the lesson with `30abc`, `abc` and `99999999999999999999` as the age,
 * and match each message to the check that caught it.
 *
 * THE ANSWER:
 * The lesson prints the same message for all three, but a different part of
 * its `if` catches each one:
 * - `abc`: `end == argv[2]`. No digits at all, so `strtol` read nothing.
 * - `30abc`: `*end != '\0'`. It read 30, then stopped at the `a`.
 * - `99999999999999999999`: `parsed_age > 150`. Too big for a `long`, so
 *   `strtol` returned the largest `long`, and the range check rejected it.
 *
 * This program runs the lesson's checks one at a time on each of the three,
 * and says which one caught it.
 */

#include <stdio.h>
#include <stdlib.h>

// --- Function Prototypes ---
void explain_age(char *text);

int main(void)
{
    // The three ages from the exercise, plus a good one for comparison.
    explain_age("30abc");
    explain_age("abc");
    explain_age("99999999999999999999");
    explain_age("30");

    return 0;
}

/**
 * @brief Converts `text` the way Lesson 15 converts the age, and reports
 *        which of the lesson's checks rejects it, if any.
 */
void explain_age(char *text)
{
    char *end = NULL;
    long parsed_age = strtol(text, &end, 10);

    printf("\"%s\": strtol returned %ld", text, parsed_age);

    // The same four tests as the lesson's single `if`, in the same order,
    // so the first one that is true is the one that caught it there too.
    if (end == text)
    {
        printf(" and read no digits at all.\n");
        printf("  Caught by: end == argv[2]\n\n");
    }
    else if (*end != '\0')
    {
        printf(", then stopped at \"%s\".\n", end);
        printf("  Caught by: *end != '\\0'\n\n");
    }
    else if (parsed_age < 0 || parsed_age > 150)
    {
        printf(", which is outside 0 to 150.\n");
        printf("  Caught by: parsed_age < 0 || parsed_age > 150\n\n");
    }
    else
    {
        printf(".\n");
        printf("  Accepted: a whole number from 0 to 150.\n\n");
    }
}

/*
 * WHAT YOU SEE
 *
 * On a 64-bit Linux or macOS system:
 *
 *   "30abc": strtol returned 30, then stopped at "abc".
 *     Caught by: *end != '\0'
 *
 *   "abc": strtol returned 0 and read no digits at all.
 *     Caught by: end == argv[2]
 *
 *   "99999999999999999999": strtol returned 9223372036854775807, which is
 *   outside 0 to 150.
 *     Caught by: parsed_age < 0 || parsed_age > 150
 *
 *   "30": strtol returned 30.
 *     Accepted: a whole number from 0 to 150.
 *
 * WHAT IT TEACHES
 *
 * - "abc" gives 0, exactly what `atoi` would give. Only `end` shows that 0
 *   was not really typed. That is the lesson's reason to prefer `strtol`.
 * - "30abc" shows `strtol` stopping at the first character that is not a
 *   digit and leaving `end` pointing at it; the program prints the rest of
 *   the string from there.
 * - 9223372036854775807 is the largest `long` on a 64-bit system (2 to the
 *   power 63, minus 1). `strtol` cannot report "too big" through its return
 *   value, so it returns this limit and sets `errno` to ERANGE. The lesson
 *   gets away without checking `errno` because the limit is far above 150;
 *   Exercise 2, which has no such range, has to check it.
 *
 * The lesson's one `if` joins the tests with `||`, and `||` stops at the
 * first true test (Lesson 13), so the order matters: `*end` is only looked
 * at after `end == argv[2]` has been ruled out.
 *
 * HOW TO COMPILE AND RUN:
 *   cc -Wall -Wextra -std=c17 -o 3_which_check 3_which_check.c
 *   ./3_which_check
 */
