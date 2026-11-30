/**
 * @file 3_missing_directory.c
 * @brief Lesson 14, Exercise 3: what happens, and why
 * @author dunamismax
 * @date 11-30-2026
 *
 * THE EXERCISE:
 * Change the file name to a directory that does not exist, such as
 * `"no/such/dir/file.txt"`, and check that the error message appears.
 *
 * THE ANSWER:
 * `fopen` returns NULL, because it can create a FILE but not the
 * directories on the way to it. The program prints its error message to
 * stderr and exits with status 1, before it writes or reads anything.
 */

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    FILE *file_pointer = NULL;
    char *filename = "no/such/dir/file.txt"; // The only line that changed.

    printf("--- Part 1: Writing to a file ---\n");

    file_pointer = fopen(filename, "w");

    // This is the check the exercise is about. Without it, the next line
    // would hand NULL to `fprintf`, and the program would crash.
    if (file_pointer == NULL)
    {
        fprintf(stderr, "Error: Could not open file '%s' for writing.\n", filename);
        exit(1);
    }

    // None of what follows runs when the directory is missing.
    printf("Writing data to %s...\n", filename);
    fprintf(file_pointer, "Hello, File!\n");

    if (fclose(file_pointer) != 0)
    {
        fprintf(stderr, "Error: Could not finish writing '%s'.\n", filename);
        exit(1);
    }
    file_pointer = NULL;
    printf("Successfully wrote to and closed the file.\n");

    return 0;
}

/*
 * WHAT YOU SEE
 *
 *   --- Part 1: Writing to a file ---
 *   Error: Could not open file 'no/such/dir/file.txt' for writing.
 *
 * Run `echo $?` straight afterwards and the shell prints 1, the status
 * `exit(1)` returned. Scripts and other programs read that number to learn
 * that something went wrong.
 *
 * WHY THE CHECK MATTERS
 *
 * The program cannot know in advance that a directory is missing, the disk
 * is read-only or the user lacks permission. `fopen` finds out, and NULL is
 * the only way it can tell you. A program that skips the check passes NULL
 * on to `fprintf`, which is undefined behavior and usually a crash, far from
 * the real cause.
 *
 * The message goes to `stderr`, not `stdout`. Run
 * `./3_missing_directory > out.txt` and the error still appears on the
 * screen while the normal output goes to the file: errors stay visible even
 * when output is redirected.
 *
 * HOW TO COMPILE AND RUN:
 *   cc -Wall -Wextra -std=c17 -o 3_missing_directory 3_missing_directory.c
 *   ./3_missing_directory
 */
