/**
 * @file 2_count_lines.c
 * @brief Lesson 14, Exercise 2: one possible solution
 * @author dunamismax
 * @date 11-30-2026
 *
 * THE EXERCISE:
 * Count the lines while reading the file back and print the total at the
 * end.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    FILE *file_pointer = NULL;
    char *filename = "my_first_file.txt";

    // --- Write the lesson's three lines ---
    file_pointer = fopen(filename, "w");
    if (file_pointer == NULL)
    {
        fprintf(stderr, "Error: Could not open file '%s' for writing.\n", filename);
        exit(1);
    }
    fprintf(file_pointer, "Hello, File!\n");
    fprintf(file_pointer, "This is the second line.\n");
    fprintf(file_pointer, "Player: %s, Score: %d\n", "Max", 100);
    if (fclose(file_pointer) != 0)
    {
        fprintf(stderr, "Error: Could not finish writing '%s'.\n", filename);
        exit(1);
    }
    file_pointer = NULL;

    // --- Read it back, counting as we go ---
    char line_buffer[256];
    int line_count = 0;
    int line_is_open = 0; // 1 while we are in the middle of a line.

    file_pointer = fopen(filename, "r");
    if (file_pointer == NULL)
    {
        fprintf(stderr, "Error: Could not open file '%s' for reading.\n", filename);
        exit(1);
    }

    while (fgets(line_buffer, sizeof(line_buffer), file_pointer) != NULL)
    {
        printf("%s", line_buffer);

        // A line ENDS where its '\n' is. `fgets` stops after the '\n', so
        // a complete line arrives with '\n' as its last character. Count
        // the line there, not each time `fgets` returns.
        size_t length = strlen(line_buffer);
        if (length > 0 && line_buffer[length - 1] == '\n')
        {
            line_count++;
            line_is_open = 0;
        }
        else
        {
            line_is_open = 1;
        }
    }

    // The last line of a file may have no '\n' after it. It is still a line.
    if (line_is_open)
    {
        line_count++;
    }

    fclose(file_pointer);

    printf("\nThe file has %d lines.\n", line_count);

    return 0;
}

/*
 * WHY NOT JUST COUNT THE CALLS TO `fgets`?
 *
 * For this file, that gives the same answer, 3. But `fgets` fills at most
 * `sizeof(line_buffer)` bytes, 255 characters plus the `\0`. A longer line
 * comes back in pieces, one per call, and only the last piece ends with
 * '\n'. Counting calls would count that one line two or three times.
 * Counting the '\n' characters counts real lines however long they are.
 *
 * Why check `length > 0` first? `fgets` always reads at least one
 * character, but if a file holds a `\0` byte (a damaged file, or one that
 * is not text at all), `strlen` stops there and can return 0. Then
 * `length - 1` would be a huge `size_t` and `line_buffer[length - 1]` would
 * read far outside the array. `&&` stops at the first FALSE condition, the
 * way Lesson 13's `||` stopped at the first true one, so when `length` is 0
 * the read never happens.
 *
 * The final check handles a file whose last line has no newline after it,
 * which many editors produce. Without it, that line would not be counted.
 *
 * HOW TO COMPILE AND RUN:
 *   cc -Wall -Wextra -std=c17 -o 2_count_lines 2_count_lines.c
 *   ./2_count_lines
 */
