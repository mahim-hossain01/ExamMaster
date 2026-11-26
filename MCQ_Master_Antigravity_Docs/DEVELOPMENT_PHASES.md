# Development Roadmap — Incremental Antigravity Workflow

## Working principle

Build in small phases. At the end of every phase, compile, run, test, and summarize the result. Do not generate the entire application in one pass.

## Phase 0 — Environment verification

- Verify Qt 6 installation and selected MinGW kit.
- Verify VS Code, CMake, and compiler.
- Build a minimal Qt Quick + C++17 desktop window.
- Confirm QML loads and C++/QML communication works.
- Record verified versions and commands.

**Checkpoint:** A minimal window builds and runs.

## Phase 1 — Architecture and application shell

- Create the approved folder structure.
- Configure CMake.
- Create application entry point.
- Create QML main window, navigation shell, and reusable design tokens.
- Create controller bridge skeletons without implementing every feature.

**Checkpoint:** App opens with the MCQ Master shell and navigation.

## Phase 2 — UI foundation

- Implement gradient background, glass cards, top navigation, sidebar, buttons, typography, and reusable components.
- Build login and role-specific dashboard layouts using clearly marked demo data.
- Match the uploaded reference image's visual direction.

**Checkpoint:** UI prototype reviewed and approved by user before expanding all screens.

## Phase 3 — OOP foundation and authentication

- Implement abstract User.
- Implement Student and Admin inheritance.
- Demonstrate virtual functions and runtime polymorphism.
- Implement authentication flow using local text-file records.
- Add registration and profile basics.

**Checkpoint:** Admin and Student can sign in and see the correct dashboard.

## Phase 4 — Manual arrays and linked lists

- Implement AnswerArray.
- Implement QuestionLinkedList.
- Implement StudentLinkedList.
- Add CRUD/search operations.
- Test edge cases.

**Checkpoint:** Student and question management works with manual linked lists.

## Phase 5 — Stack and queue

- Implement AnswerHistoryStack and connect answer undo.
- Implement circular ExamWaitingQueue.
- Test underflow, overflow, wraparound, and FIFO behavior.

**Checkpoint:** Answer undo and waiting queue work.

## Phase 6 — BST leaderboard

- Implement LeaderboardBST.
- Define deterministic score/student-ID ordering.
- Implement insert, search, delete, and descending traversal.
- Test equal scores and worst-case shape.

**Checkpoint:** Leaderboard ranks results correctly.

## Phase 7 — File persistence

- Implement FileManager and documented record formats.
- Persist students, questions, exams, and results.
- Test restart persistence, missing files, malformed records, and write failures.

**Checkpoint:** Data remains correct after closing and reopening the application.

## Phase 8 — Admin examination builder

- Build exam creation/editing screens.
- Let Admin manually select exact question records.
- Configure duration and marking scheme.
- Save the selected question IDs with the exam.
- Do not implement random subset selection.

**Checkpoint:** Admin can create an exam with a reviewed, fixed question set.

## Phase 9 — Student examination engine

- Copy selected question IDs into an attempt-specific array.
- Shuffle their order only.
- Initialize AnswerArray and AnswerHistoryStack.
- Implement question navigation, answer selection/editing, and undo.
- Implement strict timer and automatic submission.

**Checkpoint:** Complete timed exam flow works.

## Phase 10 — Evaluation, results, history, leaderboard integration

- Evaluate correct, wrong, and unanswered responses.
- Apply configurable positive/negative marking and zero floor if retained.
- Save results.
- Update exam history and leaderboard.
- Show result summaries to students and Admin.

**Checkpoint:** End-to-end exam workflow works.

## Phase 11 — Final testing and polish

- Run the complete test plan.
- Fix bugs and UI inconsistencies.
- Verify every required data structure is genuinely used.
- Review complexity and memory ownership.
- Prepare UML, flowcharts, algorithms, screenshots, report, and viva notes.

**Checkpoint:** User reviews the final application before release.

## Approval gates

Ask the user before:
- Adding a new dependency.
- Changing the selected technology.
- Introducing a database or cloud service.
- Replacing a manual data structure with an STL container.
- Changing the examination workflow.
- Changing the approved visual direction substantially.
- Deleting or migrating existing user data.
- Moving from planning/documentation into application implementation.
