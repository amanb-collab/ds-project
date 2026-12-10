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

### If you extracted the ZIP onto your Desktop

If you are unsure of the extracted folder name, open **MSYS2 UCRT64** and run the block below. It searches the Desktop for `main.cpp`, changes into that file's folder, compiles the program, and runs it. Make sure you extracted the ZIP first. The `$USERNAME` variable uses the current Windows account name.

```bash
if cd "/c/Users/$USERNAME/Desktop" 2>/dev/null; then
  :
elif cd "/c/Users/$USERNAME/OneDrive/Desktop" 2>/dev/null; then
  :
else
  echo "Could not find your Desktop folder."
  exit 1
fi

project_file="$(find . -type f -name main.cpp -print -quit)"

if [ -z "$project_file" ]; then
  echo "Could not find main.cpp on the Desktop. Make sure you extracted the ZIP."
  exit 1
fi

cd "$(dirname "$project_file")" &&
echo "Project folder: $PWD" &&
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o student_management.exe &&
./student_management.exe
```

See [EVALUATION_MAP.md](EVALUATION_MAP.md) for the Evaluation 1 code sections and demonstration checklist. Later evaluation features will be added to this same application when those stages are ready.