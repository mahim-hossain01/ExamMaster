# Manual Data Structures Specification

## General restriction

The required core structures must be implemented manually in C++. Do not use STL containers such as `vector`, `list`, `stack`, `queue`, `map`, `set`, or `priority_queue` to implement these structures. Standard utilities such as `string`, `fstream`, `chrono`, and `random` are permitted.

Use dynamic allocation carefully. Every manually allocated node or array must have clear ownership and safe cleanup. Implement destructors and, where needed, correct copy/move behavior or explicitly disable copying to prevent shallow-copy bugs.

## 1. QuestionLinkedList

**Purpose:** Store the question bank.

Required operations:
- Insert question.
- Delete question by ID.
- Search question by ID.
- Update question by ID.
- Display/traverse all questions.
- Count questions.

Expected complexity:
- Insert at head: O(1).
- Search/update/delete by ID: O(n).
- Traversal: O(n).

## 2. StudentLinkedList

**Purpose:** Store student records.

Required operations:
- Insert student.
- Delete student by ID.
- Search student by ID.
- Update student.
- Display/traverse students.
- Detect duplicate student IDs.

Expected complexity:
- Insert at head: O(1).
- Search/update/delete by ID: O(n).
- Traversal: O(n).

## 3. AnswerArray

**Purpose:** Store the student's answer for each question in an active attempt.

Requirements:
- Allocate an array sized to the attempt's question count.
- Represent unanswered questions explicitly.
- Access and update by index.
- Validate indexes.
- Clear an answer when needed.
- Traverse answers for evaluation.

Expected complexity:
- Access/update: O(1).
- Traversal: O(n).

## 4. AnswerHistoryStack

**Purpose:** Undo answer changes.

Recommended behavior:
- When a student changes an answer, push a record containing question index, previous answer, and enough state to restore it.
- Apply the new answer to AnswerArray.
- When Undo is requested, pop the latest record and restore the previous answer.
- Define whether undo is available only during an active attempt; recommended: yes.
- Handle empty-stack underflow safely.
- Clear history when an attempt is submitted or discarded.

Expected complexity:
- Push: O(1).
- Pop: O(1).
- Peek: O(1).

## 5. ExamWaitingQueue

**Purpose:** Manage students waiting for examination access using FIFO order.

Implement as a circular queue with a fixed or explicitly managed capacity. Do not use `std::queue`.

Required operations:
- Enqueue student/attempt identifier.
- Dequeue next waiting student.
- Peek at front.
- Display queue.
- Detect full and empty states.
- Handle overflow and underflow safely.

Expected complexity:
- Enqueue: O(1).
- Dequeue: O(1).
- Peek: O(1).

## 6. LeaderboardBST

**Purpose:** Organize results for leaderboard display.

Use a manually implemented Binary Search Tree. Define a deterministic comparison key:
1. Higher score ranks before lower score.
2. For equal scores, use student ID as a secondary key.

A traversal should display descending scores. One valid design places higher-ranked keys in the left subtree and uses inorder traversal to display the highest score first.

Required operations:
- Insert result.
- Search result/student.
- Delete a result if required.
- Display leaderboard in rank order.
- Handle equal scores deterministically.
- Handle empty tree and deletion cases.

Expected complexity:
- Search/insert/delete: O(log n) average for a reasonably shaped tree; O(n) worst case.
- Traversal: O(n).

Do not claim the basic BST is always O(log n). It is not self-balancing.

## 7. Question order shuffling

Admin selects the exact question IDs for an exam. For each attempt, copy those selected IDs into a temporary manually managed array and shuffle the order using Fisher–Yates and `<random>`.

Important:
- Shuffle order only.
- Do not add or remove question IDs.
- Do not randomly select questions from the full question bank.
- Expected shuffle time: O(k), where k is the number of selected questions.

## 8. Required demonstrations

Prepare small test demonstrations for:
- Empty linked list and missing ID.
- Duplicate student/question IDs.
- Invalid answer-array index.
- Empty stack and multiple undo operations.
- Empty/full circular queue and wraparound.
- BST insertion, search, deletion, equal scores, and descending traversal.
- Question-order shuffle preserving the exact selected set.
