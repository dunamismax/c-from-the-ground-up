/**
 * @file 2_three_students.c
 * @brief Lesson 12, Exercise 2: one possible solution
 * @author dunamismax
 * @date 11-30-2026
 *
 * THE EXERCISE:
 * Make an array of three students and print them all with a loop.
 */

#include <stdio.h>
#include <string.h>

struct Student
{
    char name[50];
    int student_id;
    double gpa;
};

int main(void)
{
    // An array of structs is declared like any other array (Lesson 8): the
    // element type, the name, and the number of elements.
    struct Student students[3];
    int count = 3;

    // `students[0]` is one whole struct, so `.name` reaches its member.
    // Each name is far shorter than the 50 bytes `name` holds, so these
    // `strcpy` calls are safe (Lesson 9 explains why `strcpy` needs that
    // check).
    strcpy(students[0].name, "Jane Doe");
    students[0].student_id = 12345;
    students[0].gpa = 3.8;

    strcpy(students[1].name, "John Smith");
    students[1].student_id = 12346;
    students[1].gpa = 3.2;

    strcpy(students[2].name, "Ada Lovelace");
    students[2].student_id = 12347;
    students[2].gpa = 4.0;

    printf("%-15s %-6s %s\n", "Name", "ID", "GPA");
    for (int i = 0; i < count; i++)
    {
        printf("%-15s %-6d %.2f\n", students[i].name, students[i].student_id, students[i].gpa);
    }

    return 0;
}

/*
 * READING `students[i].name`
 *
 * Read it left to right: `students` is the array, `[i]` picks one struct
 * out of it, and `.name` picks one member out of that struct. The loop is
 * the same loop as Lesson 8's; only the elements are bigger.
 *
 * The three structs sit next to each other in memory, just as the integers
 * in Lesson 11's `grades` did, so `students + 1` is the address of the
 * second student, a whole struct further on.
 *
 * A number between `%` and the letter sets a minimum WIDTH: `%-15s` prints
 * the name padded with spaces to 15 characters, and the `-` puts the padding
 * after the text instead of before it (left-aligned). That is what lines up
 * the columns of the table.
 *
 * HOW TO COMPILE AND RUN:
 *   cc -Wall -Wextra -std=c17 -o 2_three_students 2_three_students.c
 *   ./2_three_students
 */
