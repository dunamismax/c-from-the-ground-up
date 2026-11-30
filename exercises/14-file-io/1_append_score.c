/**
 * @file 1_append_score.c
 * @brief Lesson 14, Exercise 1: one possible solution
 * @author dunamismax
 * @date 11-30-2026
 *
 * THE EXERCISE:
 * Open the file in append mode (`"a"`) and add a line with the current score
 * each time the program runs.
 */

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    FILE *file_pointer = NULL;
    char *filename = "score_history.txt";
    int score = 100;

    // --- Add one line to the end ---

    // "a" creates the file the first time and keeps what is already there
    // every time after that. "w" would erase the old lines on every run.
    file_pointer = fopen(filename, "a");
    if (file_pointer == NULL)
    {
        fprintf(stderr, "Error: Could not open file '%s' for appending.\n", filename);
        exit(1);
    }

    fprintf(file_pointer, "Player: %s, Score: %d\n", "Max", score);

    // As in the lesson, `fclose` is where a failed write shows up.
    if (fclose(file_pointer) != 0)
    {
        fprintf(stderr, "Error: Could not finish writing '%s'.\n", filename);
        exit(1);
    }
    file_pointer = NULL;
    printf("Added a score to %s.\n", filename);

    // --- Read the whole file back, to watch it grow ---

    char line_buffer[256];
    file_pointer = fopen(filename, "r");
    if (file_pointer == NULL)
    {
        fprintf(stderr, "Error: Could not open file '%s' for reading.\n", filename);
        exit(1);
    }

    printf("Everything in %s so far:\n", filename);
    while (fgets(line_buffer, sizeof(line_buffer), file_pointer) != NULL)
    {
        printf("%s", line_buffer);
    }

    fclose(file_pointer);

    return 0;
}

/*
 * WHAT TO EXPECT
 *
 * Run it three times. The first run creates `score_history.txt` with one
 * line; each later run adds one more, so the third run prints three lines.
 * Delete the file to start again.
 *
 * Change "a" to "w" and run it a few times: the file never holds more than
 * one line, because "w" empties it each time it opens. That difference is
 * the whole exercise.
 *
 * In append mode every write goes to the END of the file, wherever you were
 * before. That makes it the right mode for logs and histories, where old
 * lines must never be overwritten.
 *
 * HOW TO COMPILE AND RUN:
 *   cc -Wall -Wextra -std=c17 -o 1_append_score 1_append_score.c
 *   ./1_append_score
 */
