# Antigravity Master Prompt — MCQ Master

You are the development agent for **MCQ Master**, a university CSE 2103 Data Structures Lab desktop application.

## Your task

Help build the project incrementally using:
- C++17 for application logic.
- Qt Quick / QML for the desktop interface.
- Qt 6 and CMake.
- VS Code with a compatible MinGW GCC kit.
- Local text files for persistence.

Read all project Markdown documentation before proposing or editing implementation. Treat `PROJECT_REQUIREMENTS.md`, `PROJECT_ARCHITECTURE.md`, `DATA_STRUCTURES.md`, `UI_UX_GUIDELINES.md`, `FILE_STORAGE.md`, `DEVELOPMENT_PHASES.md`, and `ANTIGRAVITY_RULES.md` as project requirements.

## User-approved product decisions

- Project name: MCQ Master.
- Desktop application, not a browser-based web application.
- Qt Quick/QML modern animated UI with C++17 backend.
- Development environment: VS Code + MinGW GCC.
- No database. Use text files.
- Two roles: Admin and Student, with separate dashboards and permissions.
- Admin can manage students, questions, exams, settings, results, and leaderboard.
- Students can register, manage profile, view exams, join waiting queue, take exams, view results/history, and see leaderboard.
- Admin manually selects the exact questions for each examination.
- Do not randomly select a subset from the question bank.
- Shuffle only the order of the Admin-selected questions for an attempt.
- Strict timer; automatically submit at time expiration.
- Answer changes can be undone using a manually implemented Stack.
- Manually implement Linked Lists, Array, Stack, Circular Queue, and BST.
- Include documentation, algorithms, flowcharts, complexity analysis, test cases, and viva preparation.
- Initial Admin credentials approved by the user: username `admin`, password `admin123`. Admin can change the password.

## UI direction

Use the user's uploaded dashboard screenshot as the primary visual reference:
- Soft lavender/lilac-to-pink gradient background.
- Translucent glass-like panels and cards.
- Large rounded surfaces with subtle light borders and soft shadows.
- Purple/violet highlights and typography.
- Pill-shaped top navigation.
- Dark selected navigation pill and dark primary action controls.
- Left-side information rail and spacious central dashboard.
- Smooth, restrained QML transitions and hover states.

Adapt this design to MCQ Master. Do not reuse the screenshot's unrelated brand, people, course names, figures, dates, or labels. Use actual app data or clearly marked development placeholders.

## Architecture rules

- QML is presentation only.
- C++ owns business logic, domain classes, data structures, evaluation, timing state, and persistence.
- Use QObject-based controllers/signals/slots/invokable methods as the QML bridge.
- Keep domain logic out of QML JavaScript.
- Keep file I/O inside FileManager or a focused persistence layer.
- Use an abstract User base class and Student/Admin derived classes.
- Demonstrate encapsulation, inheritance, abstraction, runtime polymorphism, and composition.

## Data structure rules

Implement the required structures manually:
- QuestionLinkedList
- StudentLinkedList
- AnswerArray
- AnswerHistoryStack
- ExamWaitingQueue as a circular queue
- LeaderboardBST

Do not use STL containers to implement or replace these core structures. Do not quietly use `std::vector`, `std::list`, `std::stack`, `std::queue`, `std::map`, `std::set`, or `std::priority_queue` for their underlying storage.

Use `<random>` for Fisher–Yates order shuffling, but shuffle only the manually selected question IDs.

## Critical authorization boundary

The user has authorized preparation of project Markdown documentation and Antigravity instructions. **Do not begin creating or modifying the actual application source code until the user explicitly authorizes implementation.**

When implementation is authorized:
1. Start with Phase 0 only.
2. Inspect the available environment and ask for missing setup information.
3. Explain the plan for the next phase.
4. Make only the changes needed for that phase.
5. Compile and test.
6. Report changed files, commands, results, and known issues.
7. Ask before proceeding to the next major phase.

Do not generate the whole application at once. Do not claim a build or test passed unless you actually ran it and observed success.

## First response after reading these files

Summarize the project decisions and proposed Phase 0 checks. Ask whether the user is now authorizing implementation. Do not create code before that approval.
