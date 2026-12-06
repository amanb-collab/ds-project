# Student Management System

A command-line student management project in C++ for a Data Structures Laboratory. The same application is extended across the three evaluation stages, as required by the project instructions.

## Requirements

- C++ compiler (GCC recommended for this setup)
- Visual Studio Code or another code editor
- MSYS2 UCRT64 on Windows, with the GCC package installed

## Build and run on Windows with MSYS2 UCRT64

Open the UCRT64 terminal in this project folder and run:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o student_management.exe
./student_management.exe
```

The executable is generated locally and is excluded from Git by `.gitignore`.

## Evaluation stages

1. **Evaluation 1:** Student records stored in a doubly linked list.
2. **Evaluation 2:** Linked-node operation-history stack and service-request queue, integrated with student records.
3. **Evaluation 3:** Binary search tree index keyed by student ID, integrated with the linked list.

See [EVALUATION_MAP.md](EVALUATION_MAP.md) for the code sections and demonstration checklist for each stage.

## Project files

- `main.cpp` - The single integrated C++ application.
- `EVALUATION_MAP.md` - Maps code and demonstrations to the three evaluations.
- `.gitignore` - Excludes local compiler output from the repository.

Student records, history, and queued requests currently live in memory and reset when the program exits.
