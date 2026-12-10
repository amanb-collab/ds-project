#include <iostream>
#include <limits>
#include <string>

using namespace std;

// EVALUATION 1 - Student record fields used by the whole application.
// One Student value holds the required information for one student.
// StudentList nodes store these values in the doubly linked list.
struct Student {
    string id;          // Unique student ID, for example "S101"
    string fullName;    // Student's full name
    string department;  // Student's department
    int yearOfStudy = 0;     // Year of study, such as 1, 2, 3, or 4
    double gpa = 0.0;         // Grade point average
};

// EVALUATION 1 - Each list node stores one student and links to neighbors.
struct StudentNode {
    Student data;
    StudentNode* next;
    StudentNode* prev;

    explicit StudentNode(const Student& student)
        : data(student), next(nullptr), prev(nullptr) {}
};

// EVALUATION 1 - Main student-record storage and operations.
class StudentList {
private:
    StudentNode* head_;
    StudentNode* tail_;

public:
    StudentList() : head_(nullptr), tail_(nullptr) {}

    // A shallow copy would make two lists own the same dynamically allocated nodes.
    StudentList(const StudentList&) = delete;
    StudentList& operator=(const StudentList&) = delete;

    // Nodes are dynamically allocated, so release each one when the list is destroyed.
    ~StudentList() {
        clear();
    }

    bool containsId(const string& id) const {
        const StudentNode* current = head_;
        while (current != nullptr) {
            if (current->data.id == id) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    bool getById(const string& id, Student& studentOut) const {
        const StudentNode* found = findNode(id);
        if (found == nullptr) {
            return false;
        }
        studentOut = found->data;
        return true;
    }

    int count() const {
        int total = 0;
        const StudentNode* current = head_;
        while (current != nullptr) {
            ++total;
            current = current->next;
        }
        return total;
    }

    bool addToBeginning(const Student& student) {
        if (containsId(student.id)) {
            return false;
        }

        StudentNode* newNode = new StudentNode(student);
        if (head_ == nullptr) {
            head_ = newNode;
            tail_ = newNode;
            return true;
        }

        newNode->next = head_;
        head_->prev = newNode;
        head_ = newNode;
        return true;
    }

    bool addToEnd(const Student& student) {
        if (containsId(student.id)) {
            return false;
        }

        StudentNode* newNode = new StudentNode(student);

        if (head_ == nullptr) {
            // The new node is both the first and last node.
            head_ = newNode;
            tail_ = newNode;
            return true;
        }

        // Link the old tail and new node in both directions.
        newNode->prev = tail_;
        tail_->next = newNode;
        tail_ = newNode;
        return true;
    }

    bool insertAtPosition(const Student& student, int position) {
        const int currentCount = count();
        if (position < 1 || position > currentCount + 1 || containsId(student.id)) {
            return false;
        }

        if (position == 1) {
            return addToBeginning(student);
        }
        if (position == currentCount + 1) {
            return addToEnd(student);
        }

        StudentNode* current = head_;
        int currentPosition = 1;
        while (currentPosition < position - 1) {
            current = current->next;
            ++currentPosition;
        }

        StudentNode* newNode = new StudentNode(student);
        StudentNode* successor = current->next;

        newNode->prev = current;
        newNode->next = successor;
        current->next = newNode;
        successor->prev = newNode;
        return true;
    }

    bool searchById(const string& id) const {
        const StudentNode* found = findNode(id);
        if (found == nullptr) {
            cout << "No student found with ID " << id << ".\n";
            return false;
        }

        displayStudent(found->data);
        return true;
    }

    bool updateById(const string& id,
                    const string& fullName,
                    const string& department,
                    int yearOfStudy,
                    double gpa) {
        StudentNode* found = findNode(id);
        if (found == nullptr) {
            return false;
        }

        // The ID is the unique key, so update the other fields and keep the ID unchanged.
        found->data.fullName = fullName;
        found->data.department = department;
        found->data.yearOfStudy = yearOfStudy;
        found->data.gpa = gpa;
        return true;
    }

    bool deleteById(const string& id) {
        StudentNode* target = findNode(id);
        if (target == nullptr) {
            return false;
        }

        if (target->prev != nullptr) {
            target->prev->next = target->next;
        } else {
            head_ = target->next;
        }

        if (target->next != nullptr) {
            target->next->prev = target->prev;
        } else {
            tail_ = target->prev;
        }

        delete target;
        return true;
    }

    void displayForward() const {
        if (head_ == nullptr) {
            cout << "No students in the list.\n";
            return;
        }

        const StudentNode* current = head_;
        while (current != nullptr) {
            displayStudent(current->data);
            current = current->next;
        }
    }

    void displayBackward() const {
        if (tail_ == nullptr) {
            cout << "No students in the list.\n";
            return;
        }

        const StudentNode* current = tail_;
        while (current != nullptr) {
            displayStudent(current->data);
            current = current->prev;
        }
    }

    void clear() {
        StudentNode* current = head_;
        while (current != nullptr) {
            StudentNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }

        head_ = nullptr;
        tail_ = nullptr;
    }

private:
    StudentNode* findNode(const string& id) {
        StudentNode* current = head_;
        while (current != nullptr) {
            if (current->data.id == id) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }

    const StudentNode* findNode(const string& id) const {
        const StudentNode* current = head_;
        while (current != nullptr) {
            if (current->data.id == id) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }

    static void displayStudent(const Student& student) {
        cout << "ID: " << student.id
                  << " | Name: " << student.fullName
                  << " | Department: " << student.department
                  << " | Year: " << student.yearOfStudy
                  << " | GPA: " << student.gpa << '\n';
    }
};

// Shared command-line input helpers used by all three evaluation stages.
int readInteger(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Please enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readLine(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin >> ws, value);
    return value;
}

Student readStudentDetails() {
    Student student;
    student.id = readLine("Student ID: ");
    student.fullName = readLine("Full name: ");
    student.department = readLine("Department: ");

    do {
        student.yearOfStudy = readInteger("Year of study (1 or greater): ");
        if (student.yearOfStudy < 1) {
            cout << "Year of study must be at least 1.\n";
        }
    } while (student.yearOfStudy < 1);

    student.gpa = readDouble("GPA: ");
    return student;
}

// EVALUATION 1 - Menu for doubly linked list student-record operations.
void studentRecordMenu(StudentList& students) {
    int choice;
    do {
        cout << "\n--- Student Record Management (Evaluation 1) ---\n"
                  << "1. Add student at beginning\n"
                  << "2. Add student at end\n"
                  << "3. Insert student at position\n"
                  << "4. Display students head to tail\n"
                  << "5. Display students tail to head\n"
                  << "6. Search by student ID\n"
                  << "7. Update student information\n"
                  << "8. Delete student by ID\n"
                  << "9. Count students\n"
                  << "0. Return to main menu\n";
        choice = readInteger("Choose an option: ");

        switch (choice) {
        case 1: {
            const Student student = readStudentDetails();
            if (students.addToBeginning(student)) {
                cout << "Student added at the beginning.\n";
            } else {
                cout << "That student ID already exists; no student was added.\n";
            }
            break;
        }
        case 2: {
            const Student student = readStudentDetails();
            if (students.addToEnd(student)) {
                cout << "Student added at the end.\n";
            } else {
                cout << "That student ID already exists; no student was added.\n";
            }
            break;
        }
        case 3: {
            const Student student = readStudentDetails();
            const int position = readInteger("Position (1 is the beginning): ");
            if (students.insertAtPosition(student, position)) {
                cout << "Student inserted at position " << position << ".\n";
            } else {
                cout << "Could not insert: check the position and make sure the ID is unique.\n";
            }
            break;
        }
        case 4:
            students.displayForward();
            break;
        case 5:
            students.displayBackward();
            break;
        case 6: {
            const string id = readLine("Student ID to search for: ");
            students.searchById(id);
            break;
        }
        case 7: {
            const string id = readLine("Student ID to update: ");
            if (!students.containsId(id)) {
                cout << "No student found with ID " << id << ".\n";
                break;
            }

            cout << "Enter the student's updated details. The ID will remain " << id << ".\n";
            const string fullName = readLine("Full name: ");
            const string department = readLine("Department: ");
            int yearOfStudy;
            do {
                yearOfStudy = readInteger("Year of study (1 or greater): ");
                if (yearOfStudy < 1) {
                    cout << "Year of study must be at least 1.\n";
                }
            } while (yearOfStudy < 1);
            const double gpa = readDouble("GPA: ");

            if (students.updateById(id, fullName, department, yearOfStudy, gpa)) {
                cout << "Student information updated.\n";
            }
            break;
        }
        case 8: {
            const string id = readLine("Student ID to delete: ");
            if (students.deleteById(id)) {
                cout << "Student deleted.\n";
            } else {
                cout << "No student found with ID " << id << ".\n";
            }
            break;
        }
        case 9:
            cout << "Total students: " << students.count() << '\n';
            break;
        case 0:
            break;
        default:
            cout << "Invalid menu choice. Choose one of the listed numbers.\n";
        }
    } while (choice != 0);
}

int main() {
    StudentList students;
    int choice;

    do {
        cout << "\n========================================\n"
                  << "       STUDENT MANAGEMENT SYSTEM\n"
                  << "          EVALUATION 1 ONLY\n"
                  << "========================================\n"
                  << "1. Student Record Management\n"
                  << "2. Display All Student Records\n"
                  << "3. Count Students\n"
                  << "0. Exit\n";
        choice = readInteger("Enter your choice: ");

        switch (choice) {
        case 1:
            studentRecordMenu(students);
            break;
        case 2:
            students.displayForward();
            break;
        case 3:
            cout << "Total students: " << students.count() << '\n';
            break;
        case 0:
            cout << "Exiting Student Management System.\n";
            break;
        default:
            cout << "Invalid menu choice. Choose one of the listed numbers.\n";
        }
    } while (choice != 0);

    return 0;
}