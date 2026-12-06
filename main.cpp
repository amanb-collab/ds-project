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

// EVALUATION 2 - Operation history stack data types.
enum class OperationType {
    Add,
    Update,
    Delete
};

struct HistoryEntry {
    OperationType type;
    string studentId;
    string studentName;
    string description;
};

struct HistoryNode {
    HistoryEntry data;
    HistoryNode* next;

    HistoryNode(const HistoryEntry& entry, HistoryNode* nextNode)
        : data(entry), next(nextNode) {}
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

// EVALUATION 3 - BST index stores student IDs, not complete student records.
struct StudentIdTreeNode {
    string id;
    StudentIdTreeNode* left;
    StudentIdTreeNode* right;

    explicit StudentIdTreeNode(const string& studentId)
        : id(studentId), left(nullptr), right(nullptr) {}
};

class StudentIdBST {
private:
    StudentIdTreeNode* root_;

public:
    StudentIdBST() : root_(nullptr) {}

    StudentIdBST(const StudentIdBST&) = delete;
    StudentIdBST& operator=(const StudentIdBST&) = delete;

    ~StudentIdBST() {
        clear();
    }

    bool insert(const string& id) {
        bool inserted = false;
        root_ = insertNode(root_, id, inserted);
        return inserted;
    }

    bool search(const string& id) const {
        const StudentIdTreeNode* current = root_;
        while (current != nullptr) {
            if (id == current->id) {
                return true;
            }
            current = (id < current->id) ? current->left : current->right;
        }
        return false;
    }

    void displayInorder() const {
        if (isEmpty()) {
            cout << "The student ID tree is empty.\n";
            return;
        }
        displayInorder(root_);
        cout << '\n';
    }

    void displayPreorder() const {
        if (isEmpty()) {
            cout << "The student ID tree is empty.\n";
            return;
        }
        displayPreorder(root_);
        cout << '\n';
    }

    void displayPostorder() const {
        if (isEmpty()) {
            cout << "The student ID tree is empty.\n";
            return;
        }
        displayPostorder(root_);
        cout << '\n';
    }

    bool minimumId(string& idOut) const {
        if (isEmpty()) {
            return false;
        }
        const StudentIdTreeNode* current = root_;
        while (current->left != nullptr) {
            current = current->left;
        }
        idOut = current->id;
        return true;
    }

    bool maximumId(string& idOut) const {
        if (isEmpty()) {
            return false;
        }
        const StudentIdTreeNode* current = root_;
        while (current->right != nullptr) {
            current = current->right;
        }
        idOut = current->id;
        return true;
    }

    int count() const {
        return countNodes(root_);
    }

    // Height is measured in nodes: an empty tree has height 0, a one-node tree has height 1.
    int height() const {
        return heightOf(root_);
    }

    bool isEmpty() const {
        return root_ == nullptr;
    }

    bool deleteById(const string& id) {
        if (!search(id)) {
            return false;
        }
        root_ = deleteNode(root_, id);
        return true;
    }

    void clear() {
        clearNodes(root_);
        root_ = nullptr;
    }

private:
    static StudentIdTreeNode* insertNode(StudentIdTreeNode* node,
                                          const string& id,
                                          bool& inserted) {
        if (node == nullptr) {
            inserted = true;
            return new StudentIdTreeNode(id);
        }

        if (id < node->id) {
            node->left = insertNode(node->left, id, inserted);
        } else if (id > node->id) {
            node->right = insertNode(node->right, id, inserted);
        }
        return node;
    }

    static void displayInorder(const StudentIdTreeNode* node) {
        if (node == nullptr) {
            return;
        }
        displayInorder(node->left);
        cout << node->id << ' ';
        displayInorder(node->right);
    }

    static void displayPreorder(const StudentIdTreeNode* node) {
        if (node == nullptr) {
            return;
        }
        cout << node->id << ' ';
        displayPreorder(node->left);
        displayPreorder(node->right);
    }

    static void displayPostorder(const StudentIdTreeNode* node) {
        if (node == nullptr) {
            return;
        }
        displayPostorder(node->left);
        displayPostorder(node->right);
        cout << node->id << ' ';
    }

    static int countNodes(const StudentIdTreeNode* node) {
        if (node == nullptr) {
            return 0;
        }
        return 1 + countNodes(node->left) + countNodes(node->right);
    }

    static int heightOf(const StudentIdTreeNode* node) {
        if (node == nullptr) {
            return 0;
        }
        const int leftHeight = heightOf(node->left);
        const int rightHeight = heightOf(node->right);
        return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
    }

    static StudentIdTreeNode* minimumNode(StudentIdTreeNode* node) {
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    static StudentIdTreeNode* deleteNode(StudentIdTreeNode* node, const string& id) {
        if (node == nullptr) {
            return nullptr;
        }

        if (id < node->id) {
            node->left = deleteNode(node->left, id);
        } else if (id > node->id) {
            node->right = deleteNode(node->right, id);
        } else if (node->left == nullptr) {
            StudentIdTreeNode* rightChild = node->right;
            delete node;
            return rightChild;
        } else if (node->right == nullptr) {
            StudentIdTreeNode* leftChild = node->left;
            delete node;
            return leftChild;
        } else {
            StudentIdTreeNode* successor = minimumNode(node->right);
            node->id = successor->id;
            node->right = deleteNode(node->right, successor->id);
        }
        return node;
    }

    static void clearNodes(StudentIdTreeNode* node) {
        if (node == nullptr) {
            return;
        }
        clearNodes(node->left);
        clearNodes(node->right);
        delete node;
    }
};

// EVALUATION 2 - Linked-node stack for successful student operations.
class OperationHistory {
private:
    HistoryNode* top_;
    int size_;

public:
    OperationHistory() : top_(nullptr), size_(0) {}

    OperationHistory(const OperationHistory&) = delete;
    OperationHistory& operator=(const OperationHistory&) = delete;

    ~OperationHistory() {
        clear();
    }

    void push(const HistoryEntry& entry) {
        top_ = new HistoryNode(entry, top_);
        ++size_;
    }

    void pop() {
        if (isEmpty()) {
            cout << "No operation history to remove.\n";
            return;
        }

        HistoryNode* removed = top_;
        displayEntry(removed->data);
        top_ = top_->next;
        delete removed;
        --size_;
        cout << "History entry removed. The student record was not undone.\n";
    }

    void peek() const {
        if (isEmpty()) {
            cout << "No operation history.\n";
            return;
        }
        displayEntry(top_->data);
    }

    void displayHistory() const {
        if (isEmpty()) {
            cout << "No operation history.\n";
            return;
        }

        const HistoryNode* current = top_;
        while (current != nullptr) {
            displayEntry(current->data);
            current = current->next;
        }
    }

    bool isEmpty() const {
        return top_ == nullptr;
    }

    int count() const {
        return size_;
    }

    void clear() {
        while (top_ != nullptr) {
            HistoryNode* nextNode = top_->next;
            delete top_;
            top_ = nextNode;
        }
        size_ = 0;
    }

private:
    static const char* operationTypeName(OperationType type) {
        switch (type) {
        case OperationType::Add:
            return "ADD";
        case OperationType::Update:
            return "UPDATE";
        case OperationType::Delete:
            return "DELETE";
        }
        return "UNKNOWN";
    }

    static void displayEntry(const HistoryEntry& entry) {
        cout << "Operation: " << operationTypeName(entry.type)
                  << " | Student ID: " << entry.studentId
                  << " | Name: " << entry.studentName
                  << " | Description: " << entry.description << '\n';
    }
};

// EVALUATION 2 - Linked-node queue for the three allowed service requests.
enum class RequestType {
    RegistrationLetter,
    GpaReport,
    StudentRecordReport
};

enum class RequestStatus {
    Pending,
    Processed
};

struct ServiceRequest {
    int requestId;
    string studentId;
    RequestType type;
    RequestStatus status;
};

struct RequestNode {
    ServiceRequest data;
    RequestNode* next;

    RequestNode(const ServiceRequest& request, RequestNode* nextNode)
        : data(request), next(nextNode) {}
};

class ServiceRequestQueue {
private:
    RequestNode* front_;
    RequestNode* rear_;
    int nextRequestId_;
    int pendingCount_;

public:
    ServiceRequestQueue()
        : front_(nullptr), rear_(nullptr), nextRequestId_(1), pendingCount_(0) {}

    ServiceRequestQueue(const ServiceRequestQueue&) = delete;
    ServiceRequestQueue& operator=(const ServiceRequestQueue&) = delete;

    ~ServiceRequestQueue() {
        clear();
    }

    bool enqueue(const StudentList& students,
                 const string& studentId,
                 RequestType type) {
        if (!students.containsId(studentId) || !isValidRequestType(type)) {
            return false;
        }

        const ServiceRequest request{nextRequestId_, studentId, type, RequestStatus::Pending};
        RequestNode* newNode = new RequestNode(request, nullptr);

        if (rear_ == nullptr) {
            front_ = newNode;
            rear_ = newNode;
        } else {
            rear_->next = newNode;
            rear_ = newNode;
        }

        ++nextRequestId_;
        ++pendingCount_;
        return true;
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "No service requests are waiting.\n";
            return;
        }

        RequestNode* processed = front_;
        processed->data.status = RequestStatus::Processed;
        displayRequest(processed->data);
        cout << "Request processed successfully.\n";

        front_ = front_->next;
        if (front_ == nullptr) {
            rear_ = nullptr;
        }
        delete processed;
        --pendingCount_;
    }

    void front() const {
        if (isEmpty()) {
            cout << "No service requests are waiting.\n";
            return;
        }
        displayRequest(front_->data);
    }

    void displayRequests() const {
        if (isEmpty()) {
            cout << "No service requests are waiting.\n";
            return;
        }

        const RequestNode* current = front_;
        while (current != nullptr) {
            displayRequest(current->data);
            current = current->next;
        }
    }

    bool isEmpty() const {
        return front_ == nullptr;
    }

    int countRequests() const {
        return pendingCount_;
    }

    void clear() {
        while (front_ != nullptr) {
            RequestNode* nextNode = front_->next;
            delete front_;
            front_ = nextNode;
        }
        rear_ = nullptr;
        pendingCount_ = 0;
    }

private:
    static bool isValidRequestType(RequestType type) {
        return type == RequestType::RegistrationLetter
            || type == RequestType::GpaReport
            || type == RequestType::StudentRecordReport;
    }

    static const char* requestTypeName(RequestType type) {
        switch (type) {
        case RequestType::RegistrationLetter:
            return "REGISTRATION_LETTER";
        case RequestType::GpaReport:
            return "GPA_REPORT";
        case RequestType::StudentRecordReport:
            return "STUDENT_RECORD_REPORT";
        }
        return "INVALID_REQUEST_TYPE";
    }

    static const char* requestStatusName(RequestStatus status) {
        switch (status) {
        case RequestStatus::Pending:
            return "PENDING";
        case RequestStatus::Processed:
            return "PROCESSED";
        }
        return "INVALID_STATUS";
    }

    static void displayRequest(const ServiceRequest& request) {
        cout << "Request ID: " << request.requestId
                  << " | Student ID: " << request.studentId
                  << " | Type: " << requestTypeName(request.type)
                  << " | Status: " << requestStatusName(request.status) << '\n';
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

// EVALUATION 3 integration: delete the same student from both the list and BST.
bool deleteStudentById(StudentList& students,
                      StudentIdBST& studentIndex,
                      OperationHistory& history,
                      const string& id) {
    Student deletedStudent;
    if (!students.getById(id, deletedStudent) || !students.deleteById(id)) {
        return false;
    }

    studentIndex.deleteById(id);
    history.push({OperationType::Delete, id, deletedStudent.fullName,
                  "Student record deleted."});
    return true;
}

// EVALUATION 1 menu, extended in Evaluations 2 and 3 to update their structures.
void studentRecordMenu(StudentList& students,
                       OperationHistory& history,
                       StudentIdBST& studentIndex) {
    int choice;
    do {
        cout << "\n--- Student Record Management ---\n"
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
                if (studentIndex.insert(student.id)) {
                    cout << "Student added at the beginning.\n";
                    history.push({OperationType::Add, student.id, student.fullName,
                                  "Added at the beginning."});
                } else {
                    students.deleteById(student.id);
                    cout << "Could not add student because the ID already exists in the BST.\n";
                }
            } else {
                cout << "That student ID already exists; no student was added.\n";
            }
            break;
        }
        case 2: {
            const Student student = readStudentDetails();
            if (students.addToEnd(student)) {
                if (studentIndex.insert(student.id)) {
                    cout << "Student added at the end.\n";
                    history.push({OperationType::Add, student.id, student.fullName,
                                  "Added at the end."});
                } else {
                    students.deleteById(student.id);
                    cout << "Could not add student because the ID already exists in the BST.\n";
                }
            } else {
                cout << "That student ID already exists; no student was added.\n";
            }
            break;
        }
        case 3: {
            const Student student = readStudentDetails();
            const int position = readInteger("Position (1 is the beginning): ");
            if (students.insertAtPosition(student, position)) {
                if (studentIndex.insert(student.id)) {
                    cout << "Student inserted at position " << position << ".\n";
                    history.push({OperationType::Add, student.id, student.fullName,
                                  "Inserted at position " + to_string(position) + "."});
                } else {
                    students.deleteById(student.id);
                    cout << "Could not add student because the ID already exists in the BST.\n";
                }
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
                history.push({OperationType::Update, id, fullName,
                              "Student information updated."});
            }
            break;
        }
        case 8: {
            const string id = readLine("Student ID to delete: ");
            if (deleteStudentById(students, studentIndex, history, id)) {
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

// EVALUATION 3 menu for BST searches, traversals, statistics, and deletion.
void studentIndexMenu(StudentList& students,
                      OperationHistory& history,
                      StudentIdBST& studentIndex) {
    int choice;
    do {
        cout << "\n--- Student Search and Indexing (BST) ---\n"
                  << "1. Search for student ID and display full record\n"
                  << "2. Display inorder traversal\n"
                  << "3. Display preorder traversal\n"
                  << "4. Display postorder traversal\n"
                  << "5. Find minimum student ID\n"
                  << "6. Find maximum student ID\n"
                  << "7. Count BST nodes\n"
                  << "8. Calculate BST height\n"
                  << "9. Delete student by ID (updates the list and BST)\n"
                  << "0. Return to main menu\n"
                  << "(Additions and deletions in Student Record Management update this index.)\n";
        choice = readInteger("Choose an option: ");

        switch (choice) {
        case 1: {
            const string id = readLine("Student ID to search for: ");
            if (studentIndex.search(id)) {
                cout << "BST found student ID " << id << ". Full record from the linked list:\n";
                students.searchById(id);
            } else {
                cout << "Student ID " << id << " was not found in the BST.\n";
            }
            break;
        }
        case 2:
            cout << "Inorder (ascending ID): ";
            studentIndex.displayInorder();
            break;
        case 3:
            cout << "Preorder: ";
            studentIndex.displayPreorder();
            break;
        case 4:
            cout << "Postorder: ";
            studentIndex.displayPostorder();
            break;
        case 5: {
            string id;
            if (studentIndex.minimumId(id)) {
                cout << "Minimum student ID: " << id << '\n';
            } else {
                cout << "The student ID tree is empty.\n";
            }
            break;
        }
        case 6: {
            string id;
            if (studentIndex.maximumId(id)) {
                cout << "Maximum student ID: " << id << '\n';
            } else {
                cout << "The student ID tree is empty.\n";
            }
            break;
        }
        case 7:
            cout << "BST node count: " << studentIndex.count() << '\n';
            break;
        case 8:
            cout << "BST height (measured in nodes): " << studentIndex.height() << '\n';
            break;
        case 9: {
            const string id = readLine("Student ID to delete: ");
            if (deleteStudentById(students, studentIndex, history, id)) {
                cout << "Student deleted from the records and BST index.\n";
            } else {
                cout << "No student found with ID " << id << ".\n";
            }
            break;
        }
        case 0:
            break;
        default:
            cout << "Invalid menu choice. Choose one of the listed numbers.\n";
        }
    } while (choice != 0);
}

// EVALUATION 2 menu for the operation-history stack.
void operationHistoryMenu(OperationHistory& history) {
    int choice;
    do {
        cout << "\n--- Student Operation History ---\n"
                  << "1. Display history (newest to oldest)\n"
                  << "2. Peek at newest entry\n"
                  << "3. Pop newest entry\n"
                  << "4. Check whether history is empty\n"
                  << "0. Return to main menu\n";
        choice = readInteger("Choose an option: ");

        switch (choice) {
        case 1:
            history.displayHistory();
            break;
        case 2:
            history.peek();
            break;
        case 3:
            history.pop();
            break;
        case 4:
            cout << (history.isEmpty() ? "History is empty.\n" : "History has entries.\n");
            break;
        case 0:
            break;
        default:
            cout << "Invalid menu choice. Choose one of the listed numbers.\n";
        }
    } while (choice != 0);
}

// EVALUATION 2 menu for the student service-request queue.
void serviceRequestMenu(const StudentList& students, ServiceRequestQueue& requests) {
    int choice;
    do {
        cout << "\n--- Student Service Requests ---\n"
                  << "1. Create a service request\n"
                  << "2. Process oldest request\n"
                  << "3. Display oldest request\n"
                  << "4. Display all pending requests\n"
                  << "5. Check whether queue is empty\n"
                  << "6. Count pending requests\n"
                  << "0. Return to main menu\n";
        choice = readInteger("Choose an option: ");

        switch (choice) {
        case 1: {
            const string studentId = readLine("Requester student ID: ");
            cout << "Request type:\n"
                      << "1. REGISTRATION_LETTER\n"
                      << "2. GPA_REPORT\n"
                      << "3. STUDENT_RECORD_REPORT\n";
            const int typeChoice = readInteger("Choose a request type: ");

            RequestType type = RequestType::RegistrationLetter;
            if (typeChoice == 1) {
                type = RequestType::RegistrationLetter;
            } else if (typeChoice == 2) {
                type = RequestType::GpaReport;
            } else if (typeChoice == 3) {
                type = RequestType::StudentRecordReport;
            } else {
                cout << "Invalid request type; no request was created.\n";
                break;
            }

            if (requests.enqueue(students, studentId, type)) {
                cout << "Request added to the waiting queue.\n";
            } else {
                cout << "No student found with ID " << studentId
                          << "; request was rejected.\n";
            }
            break;
        }
        case 2:
            requests.dequeue();
            break;
        case 3:
            requests.front();
            break;
        case 4:
            requests.displayRequests();
            break;
        case 5:
            cout << (requests.isEmpty()
                              ? "The request queue is empty.\n"
                              : "The request queue has pending requests.\n");
            break;
        case 6:
            cout << "Pending requests: " << requests.countRequests() << '\n';
            break;
        case 0:
            break;
        default:
            cout << "Invalid menu choice. Choose one of the listed numbers.\n";
        }
    } while (choice != 0);
}

// Final integrated application menu. Each evaluation adds to this same program.
int main() {
    StudentList students;
    OperationHistory history;
    ServiceRequestQueue requests;
    StudentIdBST studentIndex;
    int choice;

    do {
        cout << "\n========================================\n"
                  << "       STUDENT MANAGEMENT SYSTEM\n"
                  << "========================================\n"
                  << "1. Student Record Management\n"
                  << "2. Student Operation History\n"
                  << "3. Student Service Requests\n"
                  << "4. Student Search and Indexing (BST)\n"
                  << "5. Display All Student Records\n"
                  << "6. System Statistics\n"
                  << "0. Exit\n";
        choice = readInteger("Enter your choice: ");

        switch (choice) {
        case 1:
            studentRecordMenu(students, history, studentIndex);
            break;
        case 2:
            operationHistoryMenu(history);
            break;
        case 3:
            serviceRequestMenu(students, requests);
            break;
        case 4:
            studentIndexMenu(students, history, studentIndex);
            break;
        case 5:
            students.displayForward();
            break;
        case 6:
            cout << "Students: " << students.count() << '\n'
                      << "Pending requests: " << requests.countRequests() << '\n'
                      << "History entries: " << history.count() << '\n'
                      << "BST height: " << studentIndex.height() << '\n';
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
