# Student Management System - Evaluation 1

This submission is the Evaluation 1 version of the C++ Student Management System. It focuses on student record management using a manually implemented doubly linked list.

## Evaluation 1 features

- Add a student at the beginning or end of the list
- Insert a student at a specified position
- Display records from head to tail and tail to head
- Search, update, and delete by unique student ID
- Count students and reject duplicate IDs
- Handle empty-list and deletion edge cases

## Get the project

Clone the repository:

```bash
git clone https://github.com/amanb-collab/ds-project.git
cd ds-project
```

Or choose **Code → Download ZIP** on GitHub, extract it, and open a terminal in the folder containing `main.cpp`.

## Build and run on Windows with MSYS2 UCRT64

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o student_management.exe
./student_management.exe
```

Other C++17 compilers may be used with their equivalent build commands. The executable is local and excluded from Git by `.gitignore`.

See [EVALUATION_MAP.md](EVALUATION_MAP.md) for the Evaluation 1 code sections and demonstration checklist. Later evaluation features will be added to this same application when those stages are ready.