# Student Management System

A command-line student management project in C++ for a Data Structures Laboratory. The same application is extended across the three evaluation stages, as required by the project instructions.

## Requirements

- C++ compiler (GCC recommended for this setup)
- Visual Studio Code or another code editor
- MSYS2 UCRT64 on Windows, with the GCC package installed

## Get the project

Either clone the repository:

```bash
git clone https://github.com/amanb-collab/ds-project.git
cd ds-project
```

Or use **Code → Download ZIP** on GitHub and extract the archive. If you already have a copy, use `cd` to move into that project's folder before compiling. The terminal prompt should show the project folder name, not `~`.

## Build and run on Windows with MSYS2 UCRT64

The commands below use GCC through MSYS2 UCRT64. Any C++17 compiler can be used, though its build and run commands may differ. Open UCRT64 in the project folder, then compile:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o student_management.exe
```

Run the program:

```bash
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
