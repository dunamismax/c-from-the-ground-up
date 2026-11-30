/**
 * @file 1_student_age.c
 * @brief Lesson 12, Exercise 1: one possible solution
 * @author dunamismax
 * @date 11-30-2026
 *
 * THE EXERCISE:
 * Add an `int age` member to `struct Student`, set it and print it.
 */

#include <stdio.h>
#include <string.h>

struct Student
{
    char name[50];
    int student_id;
    double gpa;
    int age; // The new member. It goes inside the braces with the others.
};

int main(void)
{
    struct Student student1;

    // `strcpy` never checks sizes (Lesson 9). "Jane Doe" needs 9 bytes with
    // its `\0`, and `name` holds 50, so this copy is safe.
    strcpy(student1.name, "Jane Doe");
    student1.student_id = 12345;
    student1.gpa = 3.8;
    student1.age = 20; // Set it with the dot operator, like any member.

    printf("Student Name: %s\n", student1.name);
    printf("Student ID:   %d\n", student1.student_id);
    printf("Student GPA:  %.2f\n", student1.gpa);
    printf("Student Age:  %d\n", student1.age);

    // The pointer and arrow operator from the lesson reach it too.
    struct Student *p_student = &student1;
    printf("Age through the pointer: %d\n", p_student->age);

    return 0;
}

/*
 * WHAT CHANGED
 *
 * One line in the struct definition. Every `struct Student` variable now has
 * room for an age, and nothing else in the program had to change: the code
 * that sets and prints the name, ID and GPA still works.
 *
 * That is the point of a struct. The BLUEPRINT is written once, in one
 * place, and every variable built from it follows it.
 *
 * Forget to set `age` and printing it shows whatever was in that memory
 * before. A struct's members start out uninitialized, just like ordinary
 * local variables, so set each one before you read it.
 *
 * HOW TO COMPILE AND RUN:
 *   cc -Wall -Wextra -std=c17 -o 1_student_age 1_student_age.c
 *   ./1_student_age
 */
