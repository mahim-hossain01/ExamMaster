# MCQ Master

### A Desktop-Based MCQ Examination Management System 


**MCQ Master** is a desktop-based Multiple Choice Question (MCQ) Examination Management System developed as an academic mini project using **C++ and Object-Oriented Programming (OOP)**. The application provides a simple platform where administrators can manage questions and examinations, while students can participate in timed examinations and view their results.

The project integrates fundamental Data Structures with practical application features to demonstrate their real-world use in software development.

---

## Project Objectives

The main objectives of this project are:

- To develop a desktop-based MCQ examination management application.
- To implement Object-Oriented Programming concepts using C++.
- To demonstrate practical applications of fundamental Data Structures.
- To provide separate interfaces for administrators and students.
- To implement examination management, answer processing, and automatic result calculation.
- To develop a modern and user-friendly graphical interface.

## Features

### Admin Panel
- Secure administrator login.
- Add, update, delete, and search MCQ questions.
- Create and manage examinations.
- Manually select questions for each examination.
- Configure examination duration and marking system.
- View student examination results.

### Student Panel
- Student registration and login.
- View available examinations.
- Participate in timed MCQ examinations.
- Navigate between questions.
- Select and change answers.
- Undo previous answer changes.
- Automatic examination submission when time expires.
- View examination results and history.

### Examination System
- Manually selected examination questions.
- Shuffled question order.
- Strict countdown timer.
- Automatic submission after time expiration.
- Automatic answer evaluation.
- Positive and negative marking system.

## Data Structures Used

This project implements three fundamental Data Structures using C++.

| Data Structure | Application | Purpose |
|---|---|---|
| Array | Examination System | Store and manage student answers. |
| Linked List | Question Management | Store, search, insert, update, and delete MCQ questions. |
| Stack | Answer Management | Maintain answer history and support undo operations. |

These data structures are implemented to demonstrate their practical applications within the examination system.

## Object-Oriented Programming Concepts

The project demonstrates the following OOP concepts:

- **Encapsulation:** Managing class data through private members and public methods.
- **Inheritance:** Reusing common properties and behaviors through class inheritance.
- **Polymorphism:** Implementing different behaviors through common interfaces.
- **Abstraction:** Hiding implementation details and exposing essential functionality.
- **Classes and Objects:** Organizing application components into reusable classes.

## Technology Stack

| Technology | Purpose |
|---|---|
| C++17 | Core programming language |
| Qt Quick / QML | Desktop graphical user interface |
| Qt 6 | Application framework |
| MinGW GCC | C++ compiler |
| Visual Studio Code | Development environment |
| CMake | Build configuration |
| Text Files | Local data storage |

**Database:** Not used. Application data is stored locally using text files.

## User Interface

The application follows a modern desktop UI design with a soft lavender and pink gradient, glassmorphism-style components, rounded cards, and smooth animations.

The interface provides separate dashboards for administrators and students to ensure simple navigation and usability.

## Project Structure

```text
MCQ-Master/
│
├── CMakeLists.txt
├── README.md
├── main.cpp
│
├── include/
│   ├── domain/
│   ├── structures/
│   ├── services/
│   └── controllers/
│
├── src/
│   ├── domain/
│   ├── structures/
│   ├── services/
│   └── controllers/
│
├── qml/
│   ├── components/
│   ├── pages/
│   └── assets/
│
├── data/
│   ├── students.txt
│   ├── questions.txt
│   ├── exams.txt
│   └── results.txt
│
└── docs/
```

*Note: The directory structure represents the proposed project organization.*

## Development Environment

The project is intended to be developed and compiled using:

- Visual Studio Code
- Qt 6 with a compatible MinGW kit
- MinGW GCC
- CMake

## Academic Significance

MCQ Master demonstrates how fundamental programming concepts and data structures can be integrated into a practical desktop application. Through this project, the implementation of arrays, linked lists, and stacks can be understood in the context of question management and examination processing.

It also provides practical experience in software design, class organization, file handling, and graphical user interface development.

## Future Improvements

Possible future improvements include:

- Additional examination management features.
- Improved result analysis.
- Exporting examination results.
- Additional question types.
- Enhanced user interface and accessibility.

## Project Information

| Information | Details |
|---|---|
| Project Name | MCQ Master |
| Project Type | Academic Mini Project |
| Programming Language | C++17 |
| Interface Framework | Qt Quick / QML |
| Development Environment | VS Code + MinGW GCC |
| Storage System | Local Text Files |
| Database | None |

---

**MCQ Master — A practical implementation of C++ OOP and fundamental Data Structures.**
