# Testing, Complexity, and Final Documentation

## 1. Functional test cases

### Authentication and roles
- Valid Admin login.
- Invalid Admin password.
- Student registration with valid information.
- Duplicate student ID/email handling.
- Valid and invalid Student login.
- Student cannot open Admin-only operations.
- Admin can change password and use the new password.

### Student management
- Add student.
- Search existing student.
- Search missing student.
- Update student.
- Delete student.
- Reject duplicate ID.
- Display empty and populated student lists.

### Question management
- Add question with all required options.
- Reject duplicate question ID.
- Update question.
- Delete question.
- Search existing/missing question.
- Validate correct-answer option.
- Handle empty question bank.

### Exam creation
- Admin selects exact questions manually.
- Reject an exam with no selected questions.
- Reject references to deleted/missing questions.
- Save and reload exam definition.
- Verify the selected question set does not change during shuffling.
- Verify only order changes between attempts when shuffle is enabled.

### Examination attempt
- Initialize answer array.
- Select an answer.
- Change an answer.
- Undo one change.
- Undo multiple changes in reverse order.
- Undo when history is empty.
- Navigate previous/next.
- Leave a question unanswered.
- Submit manually.
- Automatically submit at time expiration.
- Prevent edits after submission.
- Prevent repeated submission.

### Evaluation
- All answers correct.
- All answers wrong.
- All answers unanswered.
- Mixed correct, wrong, unanswered.
- Negative raw score and final-score floor.
- Custom marking values.
- Percentage calculation with valid maximum marks.

### Queue
- Enqueue first student.
- Enqueue multiple students.
- Dequeue in FIFO order.
- Peek front.
- Empty queue underflow.
- Full queue overflow.
- Circular wraparound.

### Stack
- Push and peek.
- Pop in LIFO order.
- Empty stack underflow.
- Undo restores the exact previous answer.
- Clear stack after attempt submission.

### BST leaderboard
- Insert one result.
- Insert multiple scores.
- Search existing/missing student.
- Equal scores use student ID tie-break.
- Descending ranking traversal.
- Delete leaf node.
- Delete node with one child.
- Delete node with two children.
- Empty tree traversal.

### File handling
- Missing data file.
- Unreadable file.
- Malformed record.
- Empty file.
- Save and reload.
- Restart application and verify persistence.
- Failed write does not silently destroy valid previous data.

## 2. Complexity reference

| Operation | Expected complexity |
|---|---:|
| Array access/update | O(1) |
| Array traversal | O(n) |
| Linked-list insertion at head | O(1) |
| Linked-list search/delete by ID | O(n) |
| Linked-list traversal | O(n) |
| Stack push/pop/peek | O(1) |
| Circular queue enqueue/dequeue | O(1) |
| BST search/insert/delete | O(log n) average, O(n) worst |
| BST traversal | O(n) |
| Fisher–Yates shuffle | O(k) |
| Evaluate k questions | O(k) |
| Display s leaderboard entries | O(s) |

State assumptions. A basic unbalanced BST can degrade to O(n) in the worst case.

## 3. Required diagrams

Prepare and verify:
- Use-case diagram for Admin and Student.
- Class diagram showing User inheritance and key service/data-structure relationships.
- Application architecture diagram.
- Admin workflow flowchart.
- Student registration/login flowchart.
- Manual exam creation flowchart.
- Examination attempt and automatic submission flowchart.
- Evaluation and leaderboard update flowchart.
- Data-structure diagrams for linked list, array, stack, circular queue, and BST.

## 4. Algorithms and pseudocode

Document:
- Student insertion/search/update/delete.
- Question insertion/search/update/delete.
- Answer update and undo using Stack.
- Circular queue enqueue/dequeue.
- BST insertion/search/deletion and descending traversal.
- Fisher–Yates shuffle of selected question order.
- Timer deadline check and automatic submission.
- Positive/negative marking evaluation.
- Leaderboard tie-breaking.

## 5. Final report outline

1. Cover Page
2. Abstract
3. Introduction
4. Problem Statement
5. Objectives
6. System Requirements
7. System Architecture
8. OOP Concepts Used
9. Data Structures and Justification
10. Algorithms and Pseudocode
11. Time and Space Complexity
12. Flowcharts and UML Diagrams
13. Implementation Details
14. Screenshots
15. Test Cases and Results
16. Limitations and Future Improvements
17. Conclusion
18. References

## 6. Viva preparation

Prepare concise explanations and code walkthroughs for:
- Why User is abstract.
- How Student and Admin inherit from User.
- Where runtime polymorphism occurs.
- Why each data structure is used.
- How Stack undo works.
- How circular queue wraparound works.
- How BST ranks equal scores.
- Why shuffle changes order but not selected questions.
- How the timer triggers automatic submission.
- How text-file persistence works without a database.
- Time and space complexity of important operations.
- Limitations of a local desktop prototype.
