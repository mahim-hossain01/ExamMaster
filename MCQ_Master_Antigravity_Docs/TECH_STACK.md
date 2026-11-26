# Technology Stack and Environment

## 1. Approved stack

| Area | Technology |
|---|---|
| Programming language | C++17 |
| Desktop UI | Qt Quick / QML |
| UI controls | Qt Quick Controls |
| UI styling | QML components, gradients, opacity, rounded rectangles |
| Build system | CMake |
| IDE | Visual Studio Code |
| Compiler | MinGW GCC |
| Persistence | Standard C++ file streams and local `.txt` files |
| Time measurement | `std::chrono` |
| Randomization | `<random>` |
| Data structures | Manually implemented C++ classes |

## 2. Architecture boundary

- QML is responsible for presentation, navigation, visual states, input controls, and animations.
- C++ is responsible for business rules, OOP classes, data structures, examination workflow, evaluation, and file operations.
- Expose selected C++ controller/service objects to QML through Qt's supported QObject properties, signals, slots, and invokable methods.
- Do not place core exam evaluation or data-structure algorithms in QML/JavaScript.
- Do not make QML directly read or write persistence files.

## 3. Qt modules to investigate/use

Use the Qt 6 modules needed for a Qt Quick desktop application, typically:
- Qt Core
- Qt Gui
- Qt Qml
- Qt Quick
- Qt Quick Controls

Use only modules actually required by the implementation. Avoid unnecessary dependencies.

## 4. Build and environment requirements

Before implementation:
1. Confirm the installed Qt version supports the selected MinGW kit.
2. Confirm the MinGW compiler version and architecture match the Qt kit.
3. Confirm CMake is available and configured in VS Code.
4. Create and test a minimal Qt Quick + C++17 application before building the full system.
5. Record exact setup commands and versions in the project README once verified.

Do not assume that any Qt installation path, compiler version, or kit is present. Ask the user or inspect the environment when implementation begins.

## 5. Important compatibility rule

Qt binaries and the MinGW compiler must be compatible. Do not mix a Qt build made for MSVC with a MinGW compiler. If the current setup cannot build the selected Qt kit, explain the issue and ask before changing the toolchain.

## 6. Dependency policy

Prefer Qt and the C++ standard library. Do not add a third-party dependency without explaining why it is needed and obtaining user approval.
