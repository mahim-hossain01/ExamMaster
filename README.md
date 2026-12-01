
<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:0F172A,100:2563EB&height=220&section=header&text=MCQ%20Master&fontSize=65&fontColor=FFFFFF&animation=fadeIn&desc=Desktop%20Examination%20Management%20System&descAlignY=72&descSize=18" width="100%" />

![C++](https://img.shields.io/badge/C++-17-00599C?style=for-the-badge&logo=cplusplus)
![Qt](https://img.shields.io/badge/Qt-6.5+-41CD52?style=for-the-badge&logo=qt&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.21+-064F8C?style=for-the-badge&logo=cmake)
![Platform](https://img.shields.io/badge/Platform-Desktop-475569?style=for-the-badge)

![Stars](https://img.shields.io/github/stars/mahim-hossain01/ExamMaster?style=flat-square)
![Forks](https://img.shields.io/github/forks/mahim-hossain01/ExamMaster?style=flat-square)
![Last Commit](https://img.shields.io/github/last-commit/mahim-hossain01/ExamMaster/mcq-master?style=flat-square)

**A desktop examination system demonstrating the practical implementation of fundamental data structures.**

[Overview](#overview) •
[Features](#features) •
[Data Structures](#data-structures) •
[Architecture](#system-architecture) •
[Installation](#installation)

</div>

---

## Overview

MCQ Master is an academic desktop application developed using C++ and Qt Quick (QML).

The project demonstrates how fundamental data structures can be applied to a practical examination management system, including question management, examination navigation, answer restoration and result generation.

## Features

| Administrator | Student |
| :--- | :--- |
| Administrator login | Student login |
| Add examination questions | Start an examination |
| Edit and delete questions | Answer shuffled questions |
| Configure examination settings | Navigate between questions |
| Set examination duration | Undo previous answer changes |
| View examination results | View examination results |
| | Automatic submission on timeout |

## Data Structures

The application implements three fundamental data structures.

| Data Structure | Application | Operations |
| :--- | :--- | :--- |
| Array | Examination questions | Storage, access, shuffling |
| Linked List | Question bank | Insertion, search, update, deletion |
| Stack | Answer change history | Push, pop, undo |

### 01. Array

Stores examination questions and supports indexed access and question shuffling.

```mermaid
flowchart LR
    A["Q3 · Index 0"] --- B["Q1 · Index 1"]
    B --- C["Q4 · Index 2"]
    C --- D["Q2 · Index 3"]
```

### 02. Linked List

Manages the question bank through connected nodes.

```mermaid
flowchart LR
    H[Head] --> A[Question 1]
    A --> B[Question 2]
    B --> C[Question 3]
    C --> N[NULL]
```

### 03. Stack

Stores previous answer states and restores the most recent answer change using the Last In, First Out principle.

```mermaid
flowchart TD
    T[Top] --> A[Latest Answer Change]
    A --> B[Previous Answer Change]
    B --> C[Earlier Answer Change]
```

## System Architecture

```mermaid
flowchart TD
    U[User] --> L[Login]
    L --> A[Administrator]
    L --> S[Student]

    A --> Q[Question Management]
    Q --> LL[Linked List]

    S --> E[Examination]
    E --> AR[Array]
    E --> ST[Stack]
    E --> R[Results]

    LL --> J[JSON Storage]
    R --> J
```

## Application Preview

MCQ Master features a modern dark-themed desktop interface with dedicated administrator and student portals. The interface is designed to provide clear navigation and a streamlined examination experience.

### Authentication

<div align="center">

<img src="ExamMaster/docs/screenshots/Login.png" alt="MCQ Master Login Interface" width="55%"/>

<p><em>Login interface for administrators and students.</em></p>

</div>

---

### Administrator Portal

#### Dashboard

Provides an overview of the question bank, examination duration, recorded results, and quick access to administrative functions.

<div align="center">

<img src="ExamMaster/docs/screenshots/admin-dashboard.png" alt="Administrator Dashboard" width="100%"/>

<p><em>Administrator dashboard and examination overview.</em></p>

</div>

#### Question Management

Allows administrators to add, edit, delete, and organise multiple-choice questions.

<div align="center">

<img src="ExamMaster/docs/screenshots/question-management.png" alt="Question Management Interface" width="100%"/>

<p><em>Question bank management with question options, correct answers, and editing controls.</em></p>

</div>

#### Examination Settings

Allows administrators to configure the examination title and duration before students begin their examination.

<div align="center">

<img src="ExamMaster/docs/screenshots/examination.png" alt="Examination Settings" width="100%"/>

<p><em>Examination configuration and time limit settings.</em></p>

</div>

---

### Student Portal

#### Student Dashboard

Displays the available examination, total questions, allocated time, and options to start the examination or view results.

<div align="center">

<img src="ExamMaster/docs/screenshots/student-dashboard.png" alt="Student Dashboard" width="100%"/>

<p><em>Student portal with examination information and start controls.</em></p>

</div>

#### Examination Results

Displays examination marks, correct answers, percentage, pass or fail status, and recorded examination history.

<div align="center">

<img src="ExamMaster/docs/screenshots/result.png" alt="Examination Results" width="100%"/>

<p><em>Examination result showing marks, accuracy, and completion status.</em></p>

</div>

---

## Technology Stack

| Technology | Purpose |
| :--- | :--- |
| C++17 | Core application logic |
| Qt Quick / QML | Desktop user interface |
| CMake | Build configuration |
| JSON | Local data storage |
| MinGW GCC | C++ compilation |

## Project Structure

```text
ExamMaster/
├── src/           # C++ implementation
├── include/       # C++ header files
├── qml/           # User interface
├── resources/     # Images and icons
├── data/          # JSON data files
├── main.cpp       # Application entry point
├── CMakeLists.txt # Build configuration
└── README.md      # Project documentation
```

## Installation

### Prerequisites

- Qt 6.5 or later
- CMake 3.21 or later
- Compatible C++ compiler
- Git

### Clone the Repository

```bash
git clone -b mcq-master https://github.com/mahim-hossain01/ExamMaster.git
cd ExamMaster
```

### Build the Application

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/mingw_64"
cmake --build build --config Debug
```

Replace the example Qt path with your actual installation path.

## Examination Workflow

```mermaid
flowchart LR
    A[Login] --> B[Start Exam]
    B --> C[Shuffle Questions]
    C --> D[Answer Questions]
    D --> E[Submit]
    E --> F[View Results]
```

## Scope and Limitations

<details>
<summary>View current project limitations</summary>

- Local JSON-based storage.
- One configured examination.
- Four options per question.
- Maximum capacity of 100 questions per examination.
- Demonstration-based authentication.
- No multi-user networking.

</details>

## Future Improvements

- [ ] Database integration
- [ ] Secure authentication
- [ ] Multiple examination schedules
- [ ] Detailed result reporting
- [ ] Question import and export

## Academic Purpose

This project was developed to demonstrate practical knowledge of:

- Fundamental data structures
- Object-oriented programming
- Desktop application development
- Algorithm implementation
- Software organisation

---

<div align="center">

**MCQ Master**

*Connecting data structure concepts with practical software development.*

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:0F172A,100:2563EB&height=100&section=footer" width="100%" />

</div>
