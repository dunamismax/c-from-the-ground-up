/**
 * @file 3_print_student.c
 * @brief Lesson 12, Exercise 3: one possible solution
 * @author dunamismax
 * @date 11-30-2026
 *
 * THE EXERCISE:
 * Write `void print_student(const struct Student *s)` and use it instead of
 * the repeated `printf` calls.
 */

#include <stdio.h>
#include <string.h>

struct Student
{
    char name[50];
    int student_id;
    double gpa;
};

// --- Function Prototypes ---
// The struct must be defined above this line, so the compiler knows what a
// `struct Student` is when it reads the prototype.
void print_student(const struct Student *s);

int main(void)
{
    struct Student student1;

    // "Jane Doe" needs 9 bytes with its `\0`; `name` holds 50 (Lesson 9).
    strcpy(student1.name, "Jane Doe");
    student1.student_id = 12345;
    student1.gpa = 3.8;

    // The lesson printed the three members twice, once with `.` and once
    // through a pointer with `->`. Both become one call each.
    print_student(&student1);

    struct Student *p_student = &student1;
    printf("Modifying GPA through the pointer...\n");
    p_student->gpa = 4.0;

    // `p_student` already holds an address, so it is passed as it is.
    print_student(p_student);

    return 0;
}

/**
 * @brief Prints one student's name, ID and GPA.
 */
void print_student(const struct Student *s)
{
    printf("Student Name: %s\n", s->name);
    printf("Student ID:   %d\n", s->student_id);
    printf("Student GPA:  %.2f\n\n", s->gpa);
}

/*
 * WHY A POINTER, AND WHY `const`
 *
 * Passing `student1` itself would also work, but the function would get a
 * COPY of the whole struct: 50 bytes of name plus the rest, copied on every
 * call. A pointer is one address, however big the struct grows.
 *
 * A pointer also lets a function change the caller's struct, which a
 * printing function has no business doing. `const` rules that out: it
 * promises the function only READS through `s`. Write `s->gpa = 0.0;`
 * inside `print_student` and the compiler refuses to build it. Lesson 16
 * explains `const` in full.
 *
 * Inside the function, `s` is a pointer, so its members are reached with
 * the arrow operator, `s->name`.
 *
 * HOW TO COMPILE AND RUN:
 *   cc -Wall -Wextra -std=c17 -o 3_print_student 3_print_student.c
 *   ./3_print_student
 */
