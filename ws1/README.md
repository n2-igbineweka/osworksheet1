# Worksheet 1 — An Echo of Assembler

## Introduction
The aim of Worksheet 1 was to learn low-level 32-bit x86 assembly programming with NASM and connect it with C code using GCC and the `asm_io` library on `csctcloud.uwe.ac.uk`. I worked through calling `asm_main` from C, handling user input, writing loops and conditional checks, working with 100-element arrays, and automating builds with a `Makefile`.

## 1. Calling `asm_main` and Adding Integers (`task1.asm`)
I created `src/task1.asm` with a global `asm_main` routine called from `driver.c`'s `main` function. The program loads two 32-bit integers from memory into `EAX`, adds them together, and prints the result using `print_int` from `asm_io`.

![Task 1 Output](screenshots/w1_task1.png)

- **Evidence & Testing:** Shows assembling `task1.asm` and `asm_io.asm`, compiling `driver.c` with `-m32`, linking `./task1`, and running it to output `42`.

## 2. Interactive Integer Input (`task1_2.asm`)
I created `src/task1_2.asm` to practice reading values from the user at runtime using `asm_io` routines. It prompts for a number, reads it into `EAX`, preserves or processes it cleanly in registers, and prints the output back to the terminal.

![Task 1.2 Output](screenshots/w1_task1_2.png)

- **Evidence & Testing:** Shows building `task1_2` and running `./task1_2` across multiple interactive runs (`22` and `30`) to confirm dynamic input handling.

## 3. Conditional Checks and Welcome Loop (`welcome_loop.asm`)
I created `src/welcome_loop.asm` to ask for the user's name and how many times to print a welcome message. Using `cmp` and conditional jumps, the program checks that the count is greater than `50` and less than `100`, printing an error message if out of range or looping to print the welcome message if valid.

![Task 2 Welcome Output](screenshots/w1_task2_welcome.png)

- **Evidence & Testing:** Shows `./welcome_loop` tested with both an invalid count (triggering the error message) and a valid count inside `51..99` (printing the greeting).

## 4. 100-Element Array Initialisation and Sum (`array_sum.asm`)
I created `src/array_sum.asm` to define a 100-element 32-bit array, fill it with the numbers `1` through `100` in a loop, and add all elements together. It then outputs the final sum using `print_int`.

![Task 2 Array Sum Output](screenshots/w1_task2_arrays5050.png)

- **Evidence & Testing:** Shows building and running `./array_sum` to output `5050`, confirming `1..100` initialisation, 4-byte indexing, and loop bounds.

## 5. Range Sum with Bounds Validation (`range_sum.asm`)
I extended the array task in `src/range_sum.asm` to prompt the user for a start and end range (`1..100`). The program checks that the chosen range is valid before summing only the elements within that range and displaying the result.

![Task 2 Range Sum Output](screenshots/w1_task2_range.png)

- **Evidence & Testing:** Shows `./range_sum` tested with both a valid range and an invalid/out-of-order range to verify bounds checking and sub-range summation.

## 6. Automating Builds with a `Makefile`
I created a `Makefile` in `ws1/` with rules to assemble `.asm` files (including `-Isrc` so `asm_io.inc` is found), compile `driver.c` with `-m32`, link all executables under `all`, and remove build artifacts with `clean`.

![Makefile Clean and Build Output](screenshots/w1_make.png)

- **Evidence & Testing:** Shows `make clean && make` clearing old files and rebuilding every target cleanly with no errors.

## 7. Repository Organisation and Submission
I organised all source files, the `Makefile`, `README.md`, and testing screenshots inside the Git repository and pushed the work for submission.

![Git Status and Commit Log](screenshots/w1_git_status.png)

- **Evidence & Testing:** Shows `git status` and recent commit history (`git log -n 2`) confirming all Worksheet 1 files and screenshots are committed and pushed.

## Worksheet 1 Summary
Worksheet 1 helped me understand how 32-bit x86 assembly programs are structured, called from C, and built into executables. I learned how to use comparisons and jumps for conditionals and loops, index arrays in memory, automate builds with `make`, and document testing evidence clearly.