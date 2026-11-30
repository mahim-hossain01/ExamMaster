# MCQ Master

MCQ Master is a beginner-friendly desktop multiple-choice examination management application developed using C++, Qt Quick (QML), and CMake. It demonstrates fundamental data structures in an examination workflow.

## Features

### Administrator
- Administrator login
- Add, edit, and delete MCQ questions
- Configure examination title and duration
- View examination results

### Student
- Student login
- Start an examination manually
- Answer shuffled MCQ questions
- Navigate between questions
- Undo a previous answer change
- Strict countdown timer and automatic submission
- View examination results

## Data Structures
- **Array:** Stores the questions selected for an examination and supports shuffling.
- **Linked List:** Stores and manages the question bank, including insertion, search, update, and deletion.
- **Stack:** Stores previous answer states so students can undo an answer change.

## Coding Style

The C++ source follows a beginner-friendly class-based style based on the project's Array, Linked List, and Stack lab exercises. It uses clear variable names, traditional loops and conditions, separate header and implementation files, consistent four-space indentation, and explanatory comments before functions and important processing steps. The QML screens and CMake configuration also use consistent indentation and comments to describe their main sections.

## Technology
- C++17
- Qt 6.5 or later (Qt Quick and Qt Quick Controls)
- CMake 3.21 or later
- MinGW GCC (use the compiler kit compatible with your Qt installation)

## Project Structure

```text
MCQ-Master/
├── main.cpp
├── CMakeLists.txt
├── src/
│   ├── Array.cpp
│   ├── LinkedList.cpp
│   ├── Stack.cpp
│   ├── Question.cpp
│   ├── Exam.cpp
│   └── Result.cpp
├── include/
│   ├── Array.h
│   ├── LinkedList.h
│   ├── Stack.h
│   ├── Question.h
│   ├── Exam.h
│   └── Result.h
├── qml/
│   ├── Main.qml
│   ├── Login.qml
│   ├── AdminDashboard.qml
│   ├── StudentDashboard.qml
│   ├── QuestionManagement.qml
│   ├── ExamManagement.qml
│   ├── Examination.qml
│   └── Result.qml
├── resources/
│   ├── images/
│   └── icons/
├── data/
│   ├── questions.json
│   ├── exam.json
│   └── results.json
└── README.md
```

## Demo Accounts

| Role | Username | Password |
|---|---|---|
| Administrator | `admin` | `admin123` |
| Student | `student` | `student123` |

These credentials are hard-coded for academic demonstration only and are not suitable for production use.

## Build Instructions

Install Qt 6.5 or later with Qt Quick, Qt Quick Controls, and a matching MinGW kit. Install CMake 3.21 or later.

Open a terminal in the project root:

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/mingw_64"
cmake --build build --config Debug
```

Replace the example Qt path with the actual Qt installation path. Run `appMCQMaster.exe` from the build output directory. If Qt platform plugins are not found, run from the Qt kit environment or deploy the required Qt runtime files.

## Data Storage

The application stores questions, examination settings, and results in JSON files under the application's `data` directory. When the question file is empty, five sample questions are created on first launch.

## Examination Rules

- Students start the examination manually.
- Questions are shuffled at the beginning of each attempt.
- The strict countdown starts with the examination.
- The application submits automatically when the timer expires.
- Students can navigate between questions.
- When an already selected answer is changed, the previous answer is stored in the Stack. The **Undo Answer Change** control restores the previous answer.

## Scope and Limitations

This is a beginner-level academic mini-project. The current version uses local JSON storage, one configured examination, four options per question, hard-coded demonstration accounts, and a maximum capacity of 100 questions per examination.

It does not provide production-grade authentication, multi-user networking, encrypted storage, or database-backed access control.

## Future Improvements
- Database integration
- Secure authentication
- Multiple examination schedules
- More detailed result reports
- Question import and export

## License
For academic and educational use.
