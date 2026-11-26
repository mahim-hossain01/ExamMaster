# Antigravity Rules — MCQ Master

## Must follow

1. Read the project documentation before making changes.
2. Work phase by phase using `DEVELOPMENT_PHASES.md`.
3. Preserve the C++17 + Qt Quick/QML architecture.
4. Keep business logic in C++, not QML.
5. Keep persistence in the FileManager layer.
6. Use text files only; no database.
7. Implement the required data structures manually.
8. Keep Admin and Student permissions separate.
9. Admin manually chooses each exam's exact question set.
10. Shuffle only the order of selected question IDs.
11. Use a strict timer and automatic submission.
12. Use the Stack to undo answer changes.
13. Keep the code readable and explainable for a university lab viva.
14. Handle errors and invalid inputs instead of assuming valid data.
15. Compile and test after each meaningful change.
16. Keep the uploaded dashboard image as the primary UI reference.
17. Use reusable QML components and avoid giant files.
18. Keep real application data separate from demo placeholders.
19. Explain any proposed dependency or architecture change before applying it.
20. Do not claim tests passed unless they were actually executed.

## Must not do

- Do not add a database.
- Do not convert the project into a web application.
- Do not replace QML with a different UI framework.
- Do not move core business logic into QML.
- Do not replace manual structures with STL containers.
- Do not implement random question selection from the whole bank.
- Do not remove the answer undo feature.
- Do not silently change marking rules or exam behavior.
- Do not hardcode sample analytics as real results.
- Do not store application data in source-code constants as a substitute for persistence.
- Do not add third-party packages without approval.
- Do not delete or overwrite existing files/data without checking and asking when uncertain.
- Do not create application code before explicit user authorization.

## Code quality expectations

- Use clear class and method names.
- Use private data members and controlled public methods.
- Use const correctness where appropriate.
- Use virtual destructors for polymorphic base classes.
- Avoid memory leaks and dangling pointers.
- Define ownership for dynamically allocated nodes.
- Validate array indexes and IDs.
- Handle empty/full stack and queue cases.
- Handle BST deletion cases.
- Keep file parsing robust.
- Separate declarations and implementations where it improves clarity.
- Add comments to explain important algorithms, not every obvious line.

## Reporting after each phase

Provide:
- Summary of what was implemented.
- List of created/modified files.
- Build command and observed result.
- Tests performed and observed results.
- Known limitations or unresolved issues.
- Proposed next phase.

Wait for user approval before proceeding to the next major phase.
