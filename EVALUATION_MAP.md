# Student Management System: Evaluation Map

## Submission rule

The project instructions require one C++ command-line application that grows across the three evaluations. Do not create three independent programs. Keep one evolving `main.cpp`: submit its current version at each evaluation, and the final version must still include the earlier stages.

The source file now has `EVALUATION 1`, `EVALUATION 2`, and `EVALUATION 3` comments to help locate the main sections. Some shared input and menu code supports more than one stage.

## Evaluation 1 - Doubly linked list (10 marks)

**Purpose:** Manage complete student records in the doubly linked list.

**Main code sections in `main.cpp`:**

- `Student`: required student fields: ID, full name, department, year of study, and GPA.
- `StudentNode`: record plus `next` and `prev` links.
- `StudentList`: head and tail, insertion at the beginning/end/position, forward and backward display, ID search, update, deletion, count, duplicate rejection, and memory cleanup.
- `studentRecordMenu`: command-line actions for the Stage 1 list.
- Shared input helpers: read menu choices and student details.

**Demonstrate:** add at both ends and at a position; display in both directions; search, update, and delete by ID; count records; reject duplicate IDs; show empty-list and deletion edge cases.

## Evaluation 2 - History stack and request queue (10 marks)

**Purpose:** Extend the same student application with operation history and service requests.

**Additions in `main.cpp`:**

- `OperationType`, `HistoryEntry`, and `HistoryNode` describe history records.
- `OperationHistory` implements the linked-node stack: `push`, `pop`, `peek`, `displayHistory`, `isEmpty`, and count.
- The student-record menu pushes entries only after successful ADD, UPDATE, and DELETE operations. `pop` removes a history entry; it does not undo the student change.
- `RequestType`, `RequestStatus`, `ServiceRequest`, and `RequestNode` describe service requests.
- `ServiceRequestQueue` implements the linked-node queue: `enqueue`, `dequeue`, `front`, `displayRequests`, `isEmpty`, and `countRequests`.
- `operationHistoryMenu` and `serviceRequestMenu` expose those operations in the CLI.

**Demonstrate:** add S101 and S102, update S101, show newest-first history, peek, pop, and verify the student record remains updated. Then enqueue the three allowed request types for existing students, show FIFO order, peek, process two requests, show the remaining request, and reject a request for a nonexistent student.

## Evaluation 3 - Binary search tree and full integration (10 marks)

**Purpose:** Add a BST index keyed by student ID while keeping the linked list as the primary store for complete records.

**Additions and integration in `main.cpp`:**

- `StudentIdTreeNode` stores an ID and left/right links.
- `StudentIdBST` implements insertion, search, inorder/preorder/postorder traversal, minimum/maximum ID, node count, height, deletion for zero/one/two children, and memory cleanup.
- Successful student additions insert the same ID into the BST. Deletions go through the coordinated helper so the list, BST, and history stay synchronized.
- BST search finds an ID in the index, then gets the complete record from `StudentList`.
- `studentIndexMenu` exposes the BST operations. The final main menu also displays all records and system statistics.

**Demonstrate:** add IDs in an order that creates left and right children; search through the BST and show the full list record; show all three traversals, minimum, maximum, count, and height; delete leaf, one-child, and two-child nodes; confirm the same IDs disappear from both the BST and the linked list.

## What to send

At each evaluation, send the current `main.cpp` version for the same application. At Evaluation 2 it includes Evaluation 1 plus the stack and queue. At Evaluation 3 it includes all three stages. The final submission also needs the brief report, sample test cases with observed results, and the required demonstration. Do not claim a test result until you have run and observed it.
