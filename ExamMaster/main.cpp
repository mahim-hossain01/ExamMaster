// ============================================================
//  main.cpp  —  Phase 5: Complete ExamMaster Application
// ============================================================

#include <iostream>
#include <string>
#include <limits>
#include <iomanip>

#include "include/User.h"
#include "include/Student.h"
#include "include/Admin.h"
#include "include/Question.h"
#include "include/Result.h"
#include "include/DynamicArray.h"
#include "include/FileManager.h"
#include "include/Leaderboard.h"

// ============================================================
//  Helpers
// ============================================================
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void printHeader() {
    std::cout << "\n";
    std::cout << "  *******************************************\n";
    std::cout << "  *          EXAMMASTER v5.0                *\n";
    std::cout << "  *   Online Examination Management System  *\n";
    std::cout << "  *******************************************\n\n";
}

void pauseScreen() {
    std::cout << "\n  Press ENTER to continue...";
    std::cin.get();
}

int getValidChoice() {
    int choice;
    while (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  Invalid input. Please enter a number: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return choice;
}

// ============================================================
//  studentLogin()
//  Uses a User* base pointer to demonstrate runtime
//  polymorphism for login() and displayDashboard().
// ============================================================
void studentLogin() {
    clearScreen();
    printHeader();
    std::cout << "  ========== STUDENT LOGIN ==========\n";

    std::cout << "  Email    : ";
    std::string email;
    std::getline(std::cin, email);

    std::cout << "  Password : ";
    std::string password;
    std::getline(std::cin, password);

    DynamicArray<Student> students = FileManager::loadStudents();

    bool found = false;
    for (int i = 0; i < students.getSize(); i++) {
        if (students[i].getEmail() == email &&
            students[i].getPassword() == password)
        {
            found = true;

            // Runtime polymorphism: User* points to a Student object
            User* activeUser = &students[i];
            activeUser->login();
            pauseScreen();

            int choice = -1;
            while (choice != 0) {
                clearScreen();
                printHeader();
                activeUser->displayDashboard();
                std::cout << "  Your choice: ";
                choice = getValidChoice();

                switch (choice) {
                    case 1: students[i].takeExam();        break;
                    case 2: students[i].viewResults();     pauseScreen(); break;
                    case 3: students[i].viewExamHistory(); pauseScreen(); break;
                    case 0: std::cout << "\n  Logged out.\n"; break;
                    default:
                        std::cout << "  Invalid choice.\n";
                        pauseScreen();
                }
            }
            break;
        }
    }

    if (!found) {
        std::cout << "\n  ✗ Login failed. Email or password is incorrect.\n";
        pauseScreen();
    }
}

// ============================================================
//  adminLogin()
//  Uses a User* base pointer for runtime polymorphism.
// ============================================================
void adminLogin() {
    clearScreen();
    printHeader();
    std::cout << "  ========== ADMIN LOGIN ==========\n";

    std::cout << "  Email    : ";
    std::string email;
    std::getline(std::cin, email);

    std::cout << "  Password : ";
    std::string password;
    std::getline(std::cin, password);

    DynamicArray<Admin> admins = FileManager::loadAdmins();

    bool found = false;
    for (int i = 0; i < admins.getSize(); i++) {
        if (admins[i].getEmail() == email &&
            admins[i].getPassword() == password)
        {
            found = true;

            // Runtime polymorphism: User* points to an Admin object
            User* activeUser = &admins[i];
            activeUser->login();
            pauseScreen();

            int choice = -1;
            while (choice != 0) {
                clearScreen();
                printHeader();
                activeUser->displayDashboard();
                std::cout << "  Your choice: ";
                choice = getValidChoice();

                switch (choice) {
                    case 1: admins[i].manageQuestions(); pauseScreen(); break;
                    case 2: admins[i].manageStudents();  pauseScreen(); break;
                    case 3: admins[i].viewLeaderboard(); pauseScreen(); break;
                    case 0: std::cout << "\n  Logged out.\n"; break;
                    default:
                        std::cout << "  Invalid choice.\n";
                        pauseScreen();
                }
            }
            break;
        }
    }

    if (!found) {
        std::cout << "\n  ✗ Login failed. Email or password is incorrect.\n";
        pauseScreen();
    }
}

// ============================================================
//  registerStudent()
//  Allows a new student to self-register from the main menu.
// ============================================================
void registerStudent() {
    clearScreen();
    printHeader();
    std::cout << "  ======= STUDENT REGISTRATION =======\n";

    DynamicArray<Student> students = FileManager::loadStudents();

    std::string id, name, email, password;
    std::cout << "  Student ID (e.g., STU003) : ";
    std::getline(std::cin, id);
    std::cout << "  Full Name                 : ";
    std::getline(std::cin, name);
    std::cout << "  Email                     : ";
    std::getline(std::cin, email);
    std::cout << "  Password                  : ";
    std::getline(std::cin, password);

    if (id.empty() || name.empty() || email.empty() || password.empty()) {
        std::cout << "\n  ✗ All fields are required.\n";
        pauseScreen();
        return;
    }

    // Check for duplicate ID or email
    for (int i = 0; i < students.getSize(); i++) {
        if (students[i].getUserID() == id || students[i].getEmail() == email) {
            std::cout << "\n  ✗ Student ID or Email already exists.\n";
            pauseScreen();
            return;
        }
    }

    Student newStudent(id, name, email, password);
    FileManager::appendStudent(newStudent);

    std::cout << "\n  ✓ Registration successful! You can now log in.\n";
    pauseScreen();
}

// ============================================================
//  viewSystemStats()
//  Displays an overview of system data using our custom structures.
// ============================================================
void viewSystemStats() {
    clearScreen();
    printHeader();
    std::cout << "  ========= SYSTEM STATISTICS =========\n";

    DynamicArray<Student>  students  = FileManager::loadStudents();
    DynamicArray<Question> questions = FileManager::loadQuestions();
    DynamicArray<Result>   results   = FileManager::loadResults();

    std::cout << "  Registered Students  : " << students.getSize()  << "\n";
    std::cout << "  Questions in Bank    : " << questions.getSize() << "\n";
    std::cout << "  Total Exams Taken    : " << results.getSize()   << "\n";

    if (!students.isEmpty()) {
        Leaderboard board(students);
        Student top = board.extractTop();
        std::cout << "  Top Student          : " << top.getName()
                  << " (" << std::fixed << std::setprecision(1)
                  << top.getAverageScore() << "%)\n";
    }
    std::cout << "  =====================================\n";
    pauseScreen();
}

// ============================================================
//  mainMenu()
// ============================================================
void mainMenu() {
    int choice = -1;
    while (choice != 0) {
        clearScreen();
        printHeader();
        std::cout << "  =========================================\n";
        std::cout << "              MAIN MENU\n";
        std::cout << "  =========================================\n";
        std::cout << "  [1] Login as Student\n";
        std::cout << "  [2] Login as Admin\n";
        std::cout << "  [3] Register as New Student\n";
        std::cout << "  [4] View System Statistics\n";
        std::cout << "  [0] Exit\n";
        std::cout << "  =========================================\n";
        std::cout << "  Your choice: ";

        choice = getValidChoice();

        switch (choice) {
            case 1: studentLogin();    break;
            case 2: adminLogin();      break;
            case 3: registerStudent(); break;
            case 4: viewSystemStats(); break;
            case 0:
                std::cout << "\n  Thank you for using ExamMaster. Goodbye!\n\n";
                break;
            default:
                std::cout << "\n  Invalid choice.\n";
                pauseScreen();
        }
    }
}

// ============================================================
//  main()
// ============================================================
int main() {
    std::cout << "\n  Initializing ExamMaster...\n";
    FileManager::seedDefaultData();

    mainMenu();
    return 0;
}
