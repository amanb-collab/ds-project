# Student Management System: Evaluation 1 Map

## Current submission

This repository version contains Evaluation 1 only. It is one C++ command-line program focused on student records stored in a manually implemented doubly linked list. Later evaluation features are not included in this version.

## Evaluation 1 - Doubly linked list (10 marks)

**Main sections in `main.cpp`:**

- `Student`: ID, full name, department, year of study, and GPA.
- `StudentNode`: one student record plus `next` and `prev` pointers.
- `StudentList`: `head_` and `tail_`, beginning/end/position insertion, forward/backward traversal, ID search, update, deletion, count, duplicate rejection, and memory cleanup.
- `studentRecordMenu`: the command-line operations for the linked list.
- Input helpers: read menu choices, student details, and text safely.

**Demonstrate:** add at the beginning and end; insert at a valid position; display in both directions; search for an existing and nonexistent ID; update a record; delete middle, first, last, and only nodes; count records; reject duplicate IDs and invalid positions; show empty-list behavior.

## Submission approach

For this evaluation, submit the current `main.cpp` and a brief report describing the doubly linked list. The later evaluation structures will be added to this same application for their respective submissions. The final project must retain earlier stages as required by the project instructions.