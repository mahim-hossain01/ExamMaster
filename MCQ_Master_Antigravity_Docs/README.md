# MCQ Master — Antigravity Project Documentation

**Project:** MCQ Master — Online MCQ Examination and Quiz Management System  
**Course:** CSE 2103 — Data Structures Lab  
**Language:** C++17  
**Desktop UI:** Qt Quick / QML  
**IDE / Compiler:** VS Code + MinGW GCC  
**Storage:** Local text files only — no database

## Purpose

This documentation package defines the requirements, architecture, UI direction, data structures, storage rules, development sequence, testing expectations, and Antigravity working rules for MCQ Master.

It is a planning and instruction package. It is **not** the application source code.

## Read these files in order

1. `PROJECT_REQUIREMENTS.md`
2. `TECH_STACK.md`
3. `PROJECT_ARCHITECTURE.md`
4. `DATA_STRUCTURES.md`
5. `UI_UX_GUIDELINES.md`
6. `FILE_STORAGE.md`
7. `DEVELOPMENT_PHASES.md`
8. `ANTIGRAVITY_MASTER_PROMPT.md`
9. `ANTIGRAVITY_RULES.md`
10. `TESTING_AND_DOCUMENTATION.md`

## Non-negotiable project decisions

- The project name is **MCQ Master**.
- Build a Windows desktop application using Qt Quick/QML for the UI and C++17 for application logic.
- Use VS Code with a MinGW GCC toolchain.
- Do not use a database of any kind.
- Persist application records in local text files.
- Admin manually creates each examination and chooses its exact questions.
- Shuffle the order of the selected questions for an exam attempt; do not randomly select a different question set.
- Use a strict examination timer and automatically submit when time expires.
- Implement answer-change undo using a manually implemented Stack.
- Implement the required data structures manually; do not replace them with STL containers.
- Prioritize both a polished UI and demonstrable OOP/DSA concepts.
- Work incrementally, compile and test each phase, and ask before making major scope changes.
- Do not create or modify application code until the user authorizes implementation. The current authorization is for preparing these Markdown instructions only.

## Uploaded design reference

Use the user's uploaded dashboard image as the primary visual reference. It has a soft lavender-to-pink gradient, translucent glass-like panels, rounded cards, a pill-shaped top navigation, a left information rail, purple typography, and selected black controls. Adapt its layout and visual language to an examination-management product; do not copy the unrelated education-platform labels or data.
