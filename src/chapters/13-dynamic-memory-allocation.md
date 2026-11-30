# Dynamic Memory Allocation

> **What you'll learn:** asking for memory at run time with `malloc`, checking the result, and giving it back with `free`.
>
> **Before you start:** Lessons 10-12.

Until now, the size of all our variables and arrays had to be known when we
wrote the program (at COMPILE-TIME). For example, `int numbers[10];` creates
an array that can hold exactly 10 integers. It can't hold 9, and it can't hold 11.

But what if we don't know how much memory we need until the program is running?
What if we want to ask the user "How many students do you want to enter?" and
then create an array of just the right size?

This is where DYNAMIC MEMORY ALLOCATION comes in. It's the ability to request
memory from the operating system at RUNTIME.

## The Stack and the Heap

Local variables (like `int x;` inside `main`) are stored on a memory region
called the STACK. The STACK is fast and memory is managed for you automatically.
When a function ends, its variables on the stack are destroyed.

Dynamically allocated memory comes from a different, large pool of memory
called the HEAP. The HEAP is more flexible, but there's a catch:
YOU are responsible for managing it. When you are done with memory from the
HEAP, you MUST give it back to the system yourself.

## Full Source

<!-- source: Part 2 - The Intermediate Path_ Deeper into C/13_dynamic_memory_allocation.c -->
```c
/**
 * @file 13_dynamic_memory_allocation.c
 * @brief Part 2, Lesson 13: Dynamic Memory Allocation
 * @author dunamismax
 * @date 06-15-2025
 *
 * This file serves as the lesson and demonstration for dynamic memory allocation.
 * It explains the concepts of the stack vs. the heap, and introduces the
 * functions `malloc()`, `free()`, and the `sizeof` operator.
 */

/*
 * =====================================================================================
 * |                                   - LESSON START -                                  |
 * =====================================================================================
 *
 * Until now, the size of all our variables and arrays had to be known when we
 * wrote the program (at COMPILE-TIME). For example, `int numbers[10];` creates
 * an array that can hold exactly 10 integers. It can't hold 9, and it can't hold 11.
 *
 * But what if we don't know how much memory we need until the program is running?
 * What if we want to ask the user "How many students do you want to enter?" and
 * then create an array of just the right size?
 *
 * This is where DYNAMIC MEMORY ALLOCATION comes in. It's the ability to request
 * memory from the operating system at RUNTIME.
 *
 * THE STACK AND THE HEAP
 * Local variables (like `int x;` inside `main`) are stored on a memory region
 * called the STACK. The STACK is fast and memory is managed for you automatically.
 * When a function ends, its variables on the stack are destroyed.
 *
 * Dynamically allocated memory comes from a different, large pool of memory
 * called the HEAP. The HEAP is more flexible, but there's a catch:
 * YOU are responsible for managing it. When you are done with memory from the
 * HEAP, you MUST give it back to the system yourself.
 */

#include <stdio.h>
#include <stdlib.h> // `malloc` and `free` are declared in the Standard Library header

// --- Part 1: `malloc` - Memory Allocation ---
// The `malloc()` function is used to request a block of memory from the HEAP.
//
// - It takes one argument: the number of BYTES you want to allocate.
// - It returns a "void pointer" (`void*`) to the start of that memory block.
//   A `void*` is a generic pointer. In C it converts automatically to the
//   pointer type we need (e.g., `int*`, `char*`), so a CAST like `(double *)`
//   is optional. We write one below to make the type visible; many C
//   programmers leave it out.
// - If `malloc()` cannot find enough free memory, it returns `NULL`. You MUST
//   always check for this!

// --- Part 2: `sizeof` - Getting The Size of a Type ---
// How do we know how many bytes an `int` or a `struct` takes up? The size can
// be different on different computers. The `sizeof` operator solves this.
// `sizeof(int)` will give us the number of bytes for a single integer.
// This makes our code portable and readable.
//
// The common pattern for `malloc` is:
// pointer = (type *)malloc(number_of_elements * sizeof(type));
// (or, without the optional cast: pointer = malloc(number_of_elements * sizeof(type));)

// --- Part 3: `free` - Giving Memory Back ---
// When you are finished with memory you allocated with `malloc()`, you MUST
// release it using the `free()` function.
//
// If you don't, you create a MEMORY LEAK. The program holds onto memory it
// no longer needs. In a long-running program, this can eventually use up all
// available memory and crash the program or even the system.
//
// `free()` takes one argument: the pointer you got from `malloc()`.

int main(void)
{
    int num_students = 0;
    double *gpa_list = NULL; // A pointer to hold the address of our dynamic array.
                             // It's good practice to initialize it to NULL.

    printf("How many student GPAs do you want to store? ");

    // We are about to pass this number to `malloc`, so it MUST be valid.
    // First check that `scanf` actually read a number (it returns 1 on success),
    // then reject non-positive counts. The `||` operator stops at the first true
    // condition, so if reading failed we never even look at `num_students`.
    if (scanf("%d", &num_students) != 1 || num_students <= 0)
    {
        printf("Invalid number of students. Exiting.\n");
        return 1; // Exit with an error code.
    }

    // --- DEMONSTRATION: The `malloc`, use, `free` cycle ---

    // 1. ALLOCATE: Request memory from the heap.
    // We want space for `num_students` doubles.
    printf("Allocating memory for %d doubles...\n", num_students);
    // `malloc` measures sizes in `size_t`, the unsigned type `strlen`
    // returned in Lesson 9 (`sizeof` gives one too). `num_students` is an
    // `int`, so we cast it to `size_t` ourselves. That is safe only because
    // we checked above that it is positive: a negative `int` would turn into
    // a huge unsigned number.
    gpa_list = (double *)malloc((size_t)num_students * sizeof(double));

    // 2. VALIDATE: ALWAYS check if malloc succeeded.
    if (gpa_list == NULL)
    {
        printf("Error: Memory allocation failed!\n");
        printf("The operating system could not provide the requested memory.\n");
        return 1; // Exit with an error code.
    }
    printf("Memory allocated successfully at address: %p\n\n", (void *)gpa_list);

    // 3. USE: Now we can use `gpa_list` just like a regular array.
    // Let's fill it with some sample data.
    for (int i = 0; i < num_students; i++)
    {
        gpa_list[i] = 2.5 + (i * 0.2); // Just some dummy values
    }

    // And print it back out to prove it works.
    printf("The stored GPAs are:\n");
    for (int i = 0; i < num_students; i++)
    {
        printf("Student %d GPA: %.2f\n", i + 1, gpa_list[i]);
    }
    printf("\n");

    // 4. FREE: We are done with the memory. We MUST return it.
    printf("Freeing the allocated memory...\n");
    free(gpa_list);

    // IMPORTANT: After freeing, the `gpa_list` pointer is now a DANGLING POINTER.
    // It points to memory that we no longer own. Using it can cause a crash.
    // It's a critical safety practice to set the pointer to NULL immediately
    // after freeing it to prevent accidental use.
    gpa_list = NULL;

    printf("Memory has been released and pointer has been set to NULL.\n");

    return 0;
}

/*
 * =====================================================================================
 * |                                    - LESSON END -                                   |
 * =====================================================================================
 *
 * Key Takeaways:
 *
 * 1.  DYNAMIC MEMORY ALLOCATION allows you to request memory at RUNTIME from the HEAP.
 * 2.  The `malloc()` function allocates a block of bytes and returns a pointer to it.
 * 3.  The `sizeof` operator should always be used with `malloc` to ensure you
 *     request the correct number of bytes, making your code portable.
 * 4.  You MUST check if `malloc` returned `NULL`, which indicates allocation failure.
 * 5.  When you are done with the memory, you MUST release it with `free()`. Failure
 *     to do so results in a MEMORY LEAK.
 * 6.  After calling `free(ptr)`, set `ptr = NULL;` to prevent using a
 *     DANGLING POINTER, which is a common and dangerous bug.
 *
 * HOW TO COMPILE AND RUN THIS CODE:
 *
 * 1. Open a terminal or command prompt.
 * 2. Navigate to the directory where you saved this file.
 * 3. Use the C compiler, `cc`, to create an executable file:
 *    `cc -Wall -Wextra -std=c17 -o 13_dynamic_memory_allocation 13_dynamic_memory_allocation.c`
 * 4. Run the executable:
 *    - On Linux/macOS:   `./13_dynamic_memory_allocation`
 *    - On Windows (WSL): `./13_dynamic_memory_allocation`
 *
 * If a program of your own (or a changed copy of this one) crashes or prints
 * numbers that make no sense, a bad pointer or memory access is the usual
 * cause. Build it again with the sanitizers turned on, by adding
 * `-g -fsanitize=address,undefined` to the command above. They stop the
 * program at the first bad access and print which line did it; Lesson 36
 * explains how to read their report.
 */
```

## How to Compile and Run

```sh
cc -Wall -Wextra -std=c17 -o 13_dynamic_memory_allocation 13_dynamic_memory_allocation.c
./13_dynamic_memory_allocation
```

If a program of your own (or a changed copy of this one) crashes or prints
numbers that make no sense, a bad pointer or memory access is the usual cause.
Build it again with `-g -fsanitize=address,undefined` added to the command.
These sanitizers stop the program at the first bad access and print which line
did it; Lesson 36 explains how to read their report.

## Try It Yourself

Practise what this lesson taught. Change a copy of the lesson file, or
start a new one.

1. Ask the user for each GPA instead of computing dummy values, checking every `scanf`.
2. Print the average of the stored GPAs before freeing the memory.
3. Remove the `free` call and build with `-fsanitize=address -g` (Clang or GCC on Linux, Clang on macOS). Read the leak report, then put `free` back.

Try each one yourself before you look at a worked solution. The solutions,
with the reasoning in their comments, are in
[`exercises/13-dynamic-memory-allocation/`](https://github.com/dunamismax/c-from-the-ground-up/tree/main/exercises/13-dynamic-memory-allocation)
in the repository and
[on this lesson's page on the website](https://cfromthegroundup.com/lessons/13-dynamic-memory-allocation#solutions).
