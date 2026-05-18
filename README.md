# Student Management System

A menu-driven console application built in C for managing student academic records. Built as a personal lab project at Dedan Kimathi University of Technology.

---

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Grade Calculation](#grade-calculation)
- [File Structure](#file-structure)
- [How to Compile and Run](#how-to-compile-and-run)
- [Program Explanation](#program-explanation)
  - [Structures Used](#structures-used)
  - [Functions Used](#functions-used)
  - [Pointer Usage](#pointer-usage)
  - [Challenges Faced](#challenges-faced)

---

## Overview

The **Student Management System** is a menu-driven console application written in C, developed as a university lab assignment at Dedan Kimathi University of Technology. It allows users to manage student records efficiently through a simple terminal-based interface.

It was built to demonstrate understanding of core C programming concepts including:

- Structures and nested structures
- Arrays of structures
- Functions
- Pointers with the `->` operator
- File handling
- Input validation
- Sorting and searching algorithms
- Menu-driven program design

---

## Features

| #   | Feature                 | Description                                                                                                     |
| --- | ----------------------- | --------------------------------------------------------------------------------------------------------------- |
| 1   | Add Student             | Input student details; average and grade are calculated automatically; duplicate admission numbers are rejected |
| 2   | Display All Students    | Prints all stored student records in a clean formatted layout                                                   |
| 3   | Search Student          | Find a student by admission number or partial name match using `strstr()`                                       |
| 4   | Update Student          | Updates a student's marks and recalculates their average and grade                                              |
| 5   | Best Performing Student | Displays the student with the highest average marks                                                             |
| 6   | Delete Student          | Removes a student record with a confirmation prompt before deletion                                             |
| 7   | Sort Students           | Sort all records by average marks — highest or lowest first                                                     |
| 8   | Exit                    | Saves all records to file and exits the program                                                                 |

---

## Example Output

```
===== STUDENT RECORDS =====

Student 1
-------------------------
Name:             Alice Mwangi
Admission Number: 1023
Age:              19
Marks:            78.00  67.00  82.00
Average:          75.67
Grade:            A
-------------------------
```

---

## Grade Calculation

| Average Marks | Grade |
| ------------- | ----- |
| 70 – 100      | A     |
| 60 – 69       | B     |
| 50 – 59       | C     |
| 40 – 49       | D     |
| Below 40      | E     |

---

## File Structure

```
.
├── main.c       # All program source code
└── README.md    # Project documentation
```

---

## How to Compile and Run

**Requirements:** GCC compiler

```bash
# Compile
gcc main.c -o main

# With stricter warning checks (recommended)
gcc -Wall -Wextra -o main main.c
```

**Run on Linux / macOS:**

```bash
./main
```

**Run on Windows:**

```bash
main.exe
```

**Sample interaction:**

```
===== STUDENT MANAGEMENT SYSTEM =====
1. Add Student
2. Display Students
3. Search Student
4. Update Student
5. Best Performing Student
6. Exit
======================================
Enter choice: 1

Enter student name: Alice Mwangi
Enter admission number: 1023
Enter age: 19
Enter marks for subject 1: 72
Enter marks for subject 2: 65
Enter marks for subject 3: 58

Student added successfully!
```

---

## Technical Highlights

### Nested Structures

Subject marks are stored using a nested struct, keeping the data model clean and grouped:

```c
typedef struct {
    float subject[3];
} Marks;

typedef struct {
    char name[50];
    int admissionNo;
    int age;
    Marks marks;
    float average;
    char grade;
} Student;
```

### File Handling

Records are automatically saved to and loaded from `students.txt` using pipe-delimited formatting so that names with spaces are parsed safely:

```
Alice Mwangi|1023|19|78.00|67.00|82.00|75.67|A
```

- Records load automatically on program startup
- Records save automatically on exit
- Array overflow is prevented during loading

### Input Validation

The program va#lidates:

- Marks outside the range 0–100 (retries the same subject)
- Duplicate admission numbers
- Empty student lists before performing operations

---

## Technologies Used

- C Programming Language
- GCC Compiler
- Standard C Libraries: `stdio.h`, `string.h`

---

### Structures Used

```text
I used the Student structure to group all related data for a single student
into one unit. This makes it easy to manage multiple students using an array
of structs (Student students[MAX_STUDENTS]) rather than maintaining separate
arrays for each field.

Fields:
  name[50]     - stores the student's full name
  admissionNo  - unique identifier for searching and updating
  age          - student's age in years
  marks[3]     - array holding marks for three subjects
  average      - computed mean of the three subject marks
  grade        - single character grade derived from the average
```

### Functions Used

```text
addStudent()      - Takes user input for a new student, validates marks (0–100),
                    calculates the average, assigns a grade, and stores the
                    record in the global array.

displayStudents() - Iterates over all stored records and prints each student's
                    details in a clean, labelled format.

searchStudent()   - Prompts for an admission number and scans the array to find
                    and display the matching record, or reports not found.

updateStudent()   - Finds a student by admission number, prompts for new marks,
                    then recalculates and updates their average and grade.

bestStudent()     - Loops through all records tracking the highest average,
                    then prints that student's full details.

calculateGrade()  - Receives a float average and returns the corresponding
                    letter grade character using a chain of if conditions.
```

### Pointer Usage

```text
I used a pointer to Student (Student *s) inside addStudent() to directly
reference the next available slot in the global students array:

    Student *s = &students[studentCount];

Instead of copying values back and forth, the pointer lets me write
directly into the array element using the arrow operator (s->name,
s->admissionNo, etc.). This avoids unnecessary data copying and is
the idiomatic C way to work with structs in arrays.

The same pointer pattern is reused in updateStudent() to locate and
modify an existing record in place.
```

### Challenges Faced

```text
1. Reading strings with spaces
   scanf("%s") stops at whitespace, so names like "Alice Mwangi" would
   only capture "Alice". Fixed by using scanf(" %[^\n]", s->name) which
   reads the full line including spaces, and the leading space discards
   any leftover newline from the previous input.

2. Input validation for marks
   When an invalid mark was entered (outside 0–100), the loop needed to
   retry the same subject rather than moving on. Solved using i-- inside
   the validation block so the loop counter steps back and prompts for
   the same subject again.

3. Menu option numbering after adding bestStudent()
   Adding a 5th feature mid-development meant updating the menu labels,
   the switch cases, and the while condition (choice != 6) all together.
   Missed one initially which caused Exit to stop working — resolved by
   checking all three places systematically.
```

---

## Future Improvements

- Dynamic memory allocation instead of a fixed-size array
- Binary file storage for faster read/write
- More advanced search and sort algorithms
- Database integration
