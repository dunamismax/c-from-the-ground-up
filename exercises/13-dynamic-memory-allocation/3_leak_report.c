/**
 * @file 3_leak_report.c
 * @brief Lesson 13, Exercise 3: what you should have seen
 * @author dunamismax
 * @date 11-30-2026
 *
 * THE EXERCISE:
 * Remove the `free` call and build with `-fsanitize=address -g` (Clang or GCC
 * on Linux, Clang on macOS). Read the leak report, then put `free` back.
 *
 * This file is the lesson's program with `free` back in place, so it is
 * clean. The comments show the report you get without it.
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
        gpa_list[i] = 2.5 + (i * 0.2);
    }

    printf("The stored GPAs are:\n");
    for (int i = 0; i < num_students; i++)
    {
        printf("Student %d GPA: %.2f\n", i + 1, gpa_list[i]);
    }

    free(gpa_list); // <-- the line the exercise removes
    gpa_list = NULL;

    printf("Memory has been released.\n");

    return 0;
}

/*
 * THE REPORT
 *
 * Without `free`, built with GCC 15 on Linux and run with 3 students, the
 * program prints its GPAs and then this (the numbers in hex differ from run
 * to run and machine to machine):
 *
 *   ==14==ERROR: LeakSanitizer: detected memory leaks
 *
 *   Direct leak of 24 byte(s) in 1 object(s) allocated from:
 *       #0 0xf0e98662015c in malloc (/usr/local/lib64/libasan.so.8+0xd015c)
 *       #1 0x000000400d28 in main /tmp/3_leak_report.c:31
 *       ...
 *
 *   SUMMARY: AddressSanitizer: 24 byte(s) leaked in 1 allocation(s).
 *
 * HOW TO READ IT
 *
 * - "Direct leak of 24 byte(s) in 1 object(s)": one block that nothing
 *   points to any more was never freed. 24 bytes is 3 doubles of 8 bytes,
 *   the 3 GPAs you asked for.
 * - "allocated from": the STACK TRACE of the `malloc` call that made it,
 *   newest call first. Frame #0 is `malloc` itself; frame #1 is the line in
 *   YOUR code that called it, line 31 of this file. That is where to start
 *   looking: find the matching `free` and see why it never runs.
 * - The program also exits with status 1 instead of 0, so a test script
 *   notices the leak even if nobody reads the report.
 *
 * The leak check runs when the program ends. A leaking program still prints
 * its results first, which is why leaks go unnoticed without a tool like
 * this.
 *
 * ON MACOS
 *
 * Apple's Clang has AddressSanitizer, but its leak checker is off by
 * default, so the program above simply exits with status 0. Turn it on
 * when you run the program:
 *
 *   ASAN_OPTIONS=detect_leaks=1 ./3_leak_report
 *
 * On an Apple Silicon Mac that prints the same report, with
 * `libclang_rt.asan_osx_dynamic.dylib` in place of `libasan.so`. If your
 * system cannot check for leaks, Linux (or WSL) can. Lesson 36 covers the
 * sanitizers in full.
 *
 * HOW TO COMPILE AND RUN:
 *   cc -Wall -Wextra -std=c17 -fsanitize=address -g -o 3_leak_report 3_leak_report.c
 *   ./3_leak_report
 */
