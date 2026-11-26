# Project Architecture and OOP Design

## 1. High-level architecture

Use a layered desktop architecture:

1. **QML Presentation Layer** — screens, controls, navigation, visual feedback, and animations.
2. **Controller / ViewModel Layer** — QObject-based bridge between QML and C++ services.
3. **Application Service Layer** — authentication, student management, question management, exam management, evaluation, and leaderboard coordination.
4. **Domain / OOP Layer** — User, Student, Admin, Question, Exam, ExamResult, and related entities.
5. **Data Structure Layer** — manually implemented linked lists, array, stack, circular queue, and BST.
6. **Persistence Layer** — FileManager reads and writes text files.

QML must not bypass the C++ service layer to manipulate domain objects or files directly.

## 2. OOP requirements

### User hierarchy

- `User` is an abstract base class.
- `Student` and `Admin` inherit from `User`.
- `User` contains common identity and account information.
- Use pure virtual functions for role-specific login/dashboard behavior where appropriate.
- Use a virtual destructor.
- Demonstrate runtime polymorphism by using base-class pointers/references to invoke overridden behavior.

### Core domain classes

- `User` — abstract common user.
- `Student` — student profile and student operations.
- `Admin` — administrator operations.
- `Question` — question ID, prompt, four options, correct option, and any required metadata.
- `Exam` — exam ID, title, selected question IDs, duration, marking settings, and availability state.
- `ExamResult` — student ID, exam ID, correct/wrong/unanswered counts, score, percentage, and submission time.
- `ExamAttempt` — active attempt state, shuffled question order, answer array, timer/deadline, and submission state.

### Service classes

- `AuthenticationService`
- `StudentManager`
- `QuestionManager`
- `ExamManager`
- `Evaluation`
- `RandomQuestionGenerator` or `QuestionOrderShuffler` — shuffle only the Admin-selected question IDs; do not choose a random subset.
- `LeaderboardManager`
- `FileManager`

### Manually implemented structure classes

- `QuestionLinkedList`
- `StudentLinkedList`
- `AnswerArray`
- `AnswerHistoryStack`
- `ExamWaitingQueue`
- `LeaderboardBST`

## 3. Controller / QML bridge proposal

Use focused QObject controllers, for example:
- `AppController`
- `AuthController`
- `AdminController`
- `StudentController`
- `ExamController`

Keep controllers thin. They validate UI requests and call service classes. Do not put the entire application into one large controller.

## 4. Suggested folder structure

```text
MCQ-Master/
├── CMakeLists.txt
├── README.md
├── main.cpp
├── include/
│   ├── domain/
│   │   ├── User.h
│   │   ├── Student.h
│   │   ├── Admin.h
│   │   ├── Question.h
│   │   ├── Exam.h
│   │   ├── ExamResult.h
│   │   └── ExamAttempt.h
│   ├── structures/
│   │   ├── QuestionLinkedList.h
│   │   ├── StudentLinkedList.h
│   │   ├── AnswerArray.h
│   │   ├── AnswerHistoryStack.h
│   │   ├── ExamWaitingQueue.h
│   │   └── LeaderboardBST.h
│   ├── services/
│   │   ├── AuthenticationService.h
│   │   ├── StudentManager.h
│   │   ├── QuestionManager.h
│   │   ├── ExamManager.h
│   │   ├── Evaluation.h
│   │   ├── QuestionOrderShuffler.h
│   │   ├── LeaderboardManager.h
│   │   └── FileManager.h
│   └── controllers/
│       ├── AppController.h
│       ├── AuthController.h
│       ├── AdminController.h
│       ├── StudentController.h
│       └── ExamController.h
├── src/
│   ├── domain/
│   ├── structures/
│   ├── services/
│   └── controllers/
├── qml/
│   ├── Main.qml
│   ├── components/
│   ├── pages/
│   │   ├── LoginPage.qml
│   │   ├── RegisterPage.qml
│   │   ├── AdminDashboard.qml
│   │   ├── StudentDashboard.qml
│   │   ├── StudentManagementPage.qml
│   │   ├── QuestionBankPage.qml
│   │   ├── ExamManagementPage.qml
│   │   ├── ExamBuilderPage.qml
│   │   ├── ExamTakingPage.qml
│   │   ├── ResultsPage.qml
│   │   ├── ExamHistoryPage.qml
│   │   └── LeaderboardPage.qml
│   └── assets/
│       ├── icons/
│       └── fonts/
├── data/
│   ├── admin.txt
│   ├── students.txt
│   ├── questions.txt
│   ├── exams.txt
│   └── results.txt
├── docs/
│   ├── algorithms.md
│   ├── flowcharts.md
│   ├── uml.md
│   └── complexity.md
└── tests/
```

This is a proposed structure. Antigravity must not create it until the user authorizes implementation.

## 5. Design principles

- Keep each class responsible for one clear concern.
- Encapsulate data members and expose controlled operations.
- Avoid global mutable state.
- Use composition to connect managers, structures, and services.
- Avoid giant classes and giant QML files.
- Handle invalid input, missing records, and failed file operations.
- Use clear naming and beginner-readable code suitable for a university viva.
