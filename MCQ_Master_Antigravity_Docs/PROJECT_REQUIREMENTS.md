# Project Requirements — MCQ Master

## 1. Project overview

MCQ Master is a desktop-based MCQ examination and quiz management system. It has two roles: Admin and Student. Admin manages student accounts, questions, examinations, settings, results, and leaderboard data. Students register, sign in, join the examination waiting queue, take examinations, review results, and view examination history.

## 2. Main objectives

- Manage student records and MCQ questions.
- Allow Admin to add, update, delete, search, and display questions.
- Allow Admin to create examinations and manually choose the exact questions in each exam.
- Provide timed examination sessions.
- Shuffle the order of questions selected by Admin without changing the selected question set.
- Store student answers in a manually implemented array.
- Support answer-change undo using a manually implemented Stack.
- Automatically evaluate submitted answers.
- Support positive and negative marking.
- Maintain examination history.
- Generate a leaderboard using a manually implemented Binary Search Tree.
- Demonstrate encapsulation, inheritance, abstraction, runtime polymorphism, and composition.
- Analyze time and space complexity.

## 3. User roles and permissions

### Admin

Admin must be able to:
- Log in and log out.
- Change the Admin password.
- Add, edit, delete, search, and view student records.
- Add, edit, delete, search, and view MCQ questions.
- Create, edit, publish, close, and manage examinations.
- Manually select the exact questions for each examination.
- Configure exam duration, question count, marks for correct answers, and penalty for wrong answers.
- View individual and overall examination results.
- View and refresh the leaderboard.
- Inspect exam history and student performance.

### Student

Student must be able to:
- Register an account and log in/log out.
- View and update their profile.
- View available examinations and their details.
- Join the examination waiting queue.
- Start an available examination when permitted.
- Navigate to previous and next questions.
- Select, change, and clear answers.
- Undo previous answer changes using the Stack.
- See remaining time.
- Submit an examination manually.
- Have the exam automatically submitted when the strict timer expires.
- View result details and previous exam history.
- View leaderboard position.

## 4. Examination rules

- Admin creates an exam and selects its questions manually from the question bank.
- The selected question set remains the same for every student taking that exam.
- The order of the selected questions is shuffled for an attempt.
- Do not perform random question selection from the entire question bank.
- Use a strict countdown/deadline.
- At zero remaining time, lock the attempt and submit it automatically.
- Student answers are stored in an AnswerArray.
- Before replacing an existing answer, push the previous answer state onto AnswerHistoryStack.
- Undo restores the most recent answer state.
- Evaluation rules are configurable by Admin.

### Default marking proposal

The source project plan proposes:
- Correct answer: +4
- Wrong answer: -1
- Unanswered: 0
- Final score must not be less than zero.

Keep these as initial defaults, but allow Admin to configure the values.

## 5. Out of scope

- No SQL, SQLite, MySQL, PostgreSQL, Firebase, or other database.
- No cloud account or remote authentication requirement.
- No web-server backend.
- No replacing manual data structures with STL containers.
- No real multi-device online examination infrastructure. This is a local desktop academic prototype unless the user later approves a scope change.

## 6. Acceptance criteria

The project is acceptable when:
- Admin and Student flows work independently.
- Student, question, exam, and result data persist after restarting the application.
- Admin can manually create an exam and choose its exact questions.
- The question order is shuffled without altering the selected set.
- The strict timer submits automatically.
- Answer selection, editing, and undo work correctly.
- Positive/negative marking is correct.
- Exam history and leaderboard update correctly.
- Required data structures are implemented manually and can be explained in a viva.
- UI matches the approved reference direction and remains usable at common desktop sizes.
- The project builds with the documented Qt/MinGW setup.
