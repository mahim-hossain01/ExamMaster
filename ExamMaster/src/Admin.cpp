// ============================================================
//  Admin.cpp  —  Implementation of the Admin class (Phase 4)
// ============================================================

#include "../include/Admin.h"
#include "../include/FileManager.h"
#include "../include/Question.h"
#include "../include/Student.h"
#include "../include/Leaderboard.h"
#include <iostream>
#include <iomanip>
#include <limits>

// --------------------------------------------------------
//  Local helper: safely read an integer within [min, max]
// --------------------------------------------------------
static int readIntInRange(int minVal, int maxVal) {
    int val;
    while (!(std::cin >> val) || val < minVal || val > maxVal) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  Enter a number between " << minVal
                  << " and " << maxVal << ": ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return val;
}

// --------------------------------------------------------
//  Default Constructor
// --------------------------------------------------------
Admin::Admin()
    : User(), adminLevel("Admin")
{}

// --------------------------------------------------------
//  Parameterized Constructor
// --------------------------------------------------------
Admin::Admin(std::string id, std::string n, std::string e,
             std::string p, std::string level)
    : User(id, n, e, p),
      adminLevel(level)
{}

// --------------------------------------------------------
//  login()
// --------------------------------------------------------
void Admin::login() {
    std::cout << "\n  [Admin Login]\n";
    std::cout << "  Welcome back, " << name << "!\n";
    std::cout << "  Admin ID    : " << userID << "\n";
    std::cout << "  Level       : " << adminLevel << "\n";
}

// --------------------------------------------------------
//  displayDashboard()
// --------------------------------------------------------
void Admin::displayDashboard() {
    std::cout << "\n";
    std::cout << "  =========================================\n";
    std::cout << "       ADMIN DASHBOARD\n";
    std::cout << "  =========================================\n";
    std::cout << "  Admin Name  : " << name << "\n";
    std::cout << "  Admin ID    : " << userID << "\n";
    std::cout << "  Level       : " << adminLevel << "\n";
    std::cout << "  -----------------------------------------\n";
    std::cout << "  [1] Manage Questions\n";
    std::cout << "  [2] Manage Students\n";
    std::cout << "  [3] View Leaderboard\n";
    std::cout << "  [0] Logout\n";
    std::cout << "  =========================================\n";
}

// ============================================================
//  manageQuestions()
//  Allows Admin to View, Add, Edit, and Delete MCQs.
// ============================================================
void Admin::manageQuestions() {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n  =========================================\n";
        std::cout << "       MANAGE QUESTIONS\n";
        std::cout << "  =========================================\n";
        std::cout << "  [1] View All Questions\n";
        std::cout << "  [2] Add New Question\n";
        std::cout << "  [3] Edit Question by ID\n";
        std::cout << "  [4] Delete Question by ID\n";
        std::cout << "  [0] Back to Dashboard\n";
        std::cout << "  -----------------------------------------\n";
        std::cout << "  Your choice: ";

        choice = readIntInRange(0, 4);

        if (choice == 1) {
            // --- View all questions ---
            DynamicArray<Question> questions = FileManager::loadQuestions();
            if (questions.isEmpty()) {
                std::cout << "\n  No questions in the database.\n";
            } else {
                std::cout << "\n  Total questions: " << questions.getSize() << "\n";
                for (int i = 0; i < questions.getSize(); i++) {
                    questions[i].display(true);
                }
            }
        }
        else if (choice == 2) {
            // --- Add a new question ---
            DynamicArray<Question> questions = FileManager::loadQuestions();

            std::string id, text, optA, optB, optC, optD, category;
            std::cout << "\n  --- Add New Question ---\n";
            std::cout << "  Question ID (e.g., Q006): ";
            std::getline(std::cin, id);

            // Check duplicate ID
            bool duplicate = false;
            for (int i = 0; i < questions.getSize(); i++) {
                if (questions[i].getQuestionID() == id) {
                    duplicate = true;
                    break;
                }
            }
            if (duplicate || id.empty()) {
                std::cout << "  ✗ Invalid or duplicate Question ID.\n";
                continue;
            }

            std::cout << "  Question Text : ";
            std::getline(std::cin, text);
            std::cout << "  Option A      : ";
            std::getline(std::cin, optA);
            std::cout << "  Option B      : ";
            std::getline(std::cin, optB);
            std::cout << "  Option C      : ";
            std::getline(std::cin, optC);
            std::cout << "  Option D      : ";
            std::getline(std::cin, optD);

            std::cout << "  Correct Option (1=A, 2=B, 3=C, 4=D): ";
            int correct = readIntInRange(1, 4);

            std::cout << "  Points (1-100): ";
            int pts = readIntInRange(1, 100);

            std::cout << "  Category      : ";
            std::getline(std::cin, category);
            if (category.empty()) category = "General";

            Question q(id, text, optA, optB, optC, optD, correct, pts, category);
            FileManager::appendQuestion(q);
            std::cout << "\n  ✓ Question " << id << " added successfully!\n";
        }
        else if (choice == 3) {
            // --- Edit an existing question ---
            DynamicArray<Question> questions = FileManager::loadQuestions();
            std::cout << "\n  Enter Question ID to edit: ";
            std::string targetID;
            std::getline(std::cin, targetID);

            int idx = -1;
            for (int i = 0; i < questions.getSize(); i++) {
                if (questions[i].getQuestionID() == targetID) {
                    idx = i;
                    break;
                }
            }

            if (idx == -1) {
                std::cout << "  ✗ Question ID not found.\n";
                continue;
            }

            questions[idx].display(true);
            std::cout << "\n  Enter new details:\n";

            std::string text, opt, category;
            std::cout << "  New Question Text : ";
            std::getline(std::cin, text);
            questions[idx].setQuestionText(text);

            char labels[4] = {'A', 'B', 'C', 'D'};
            for (int k = 0; k < 4; k++) {
                std::cout << "  New Option " << labels[k] << "      : ";
                std::getline(std::cin, opt);
                questions[idx].setOption(k, opt);
            }

            std::cout << "  Correct Option (1-4): ";
            questions[idx].setCorrectOption(readIntInRange(1, 4));

            std::cout << "  Points (1-100)      : ";
            questions[idx].setPoints(readIntInRange(1, 100));

            std::cout << "  Category            : ";
            std::getline(std::cin, category);
            if (!category.empty()) questions[idx].setCategory(category);

            FileManager::saveQuestions(questions);
            std::cout << "\n  ✓ Question " << targetID << " updated!\n";
        }
        else if (choice == 4) {
            // --- Delete a question ---
            DynamicArray<Question> questions = FileManager::loadQuestions();
            std::cout << "\n  Enter Question ID to delete: ";
            std::string targetID;
            std::getline(std::cin, targetID);

            int idx = -1;
            for (int i = 0; i < questions.getSize(); i++) {
                if (questions[i].getQuestionID() == targetID) {
                    idx = i;
                    break;
                }
            }

            if (idx == -1) {
                std::cout << "  ✗ Question ID not found.\n";
            } else {
                questions.removeAt(idx);
                FileManager::saveQuestions(questions);
                std::cout << "\n  ✓ Question " << targetID << " deleted!\n";
            }
        }
    }
}

// ============================================================
//  manageStudents()
//  Allows Admin to View, Add, Search, and Remove students.
// ============================================================
void Admin::manageStudents() {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n  =========================================\n";
        std::cout << "       MANAGE STUDENTS\n";
        std::cout << "  =========================================\n";
        std::cout << "  [1] View All Students\n";
        std::cout << "  [2] Register New Student\n";
        std::cout << "  [3] Search Student by ID\n";
        std::cout << "  [4] Remove Student by ID\n";
        std::cout << "  [0] Back to Dashboard\n";
        std::cout << "  -----------------------------------------\n";
        std::cout << "  Your choice: ";

        choice = readIntInRange(0, 4);

        if (choice == 1) {
            // --- View all students ---
            DynamicArray<Student> students = FileManager::loadStudents();
            if (students.isEmpty()) {
                std::cout << "\n  No students registered.\n";
            } else {
                std::cout << "\n  Total students: " << students.getSize() << "\n\n";
                std::cout << "  " << std::left
                          << std::setw(10) << "ID"
                          << std::setw(20) << "Name"
                          << std::setw(22) << "Email"
                          << std::setw(8)  << "Exams"
                          << std::setw(8)  << "Avg(%)" << "\n";
                std::cout << "  ------------------------------------------------------------------\n";
                for (int i = 0; i < students.getSize(); i++) {
                    std::cout << "  " << std::left
                              << std::setw(10) << students[i].getUserID()
                              << std::setw(20) << students[i].getName()
                              << std::setw(22) << students[i].getEmail()
                              << std::setw(8)  << students[i].getTotalExamsTaken()
                              << std::fixed << std::setprecision(1)
                              << students[i].getAverageScore() << "%\n";
                }
            }
        }
        else if (choice == 2) {
            // --- Register new student ---
            DynamicArray<Student> students = FileManager::loadStudents();

            std::string id, sName, sEmail, sPass;
            std::cout << "\n  --- Register New Student ---\n";
            std::cout << "  Student ID (e.g., STU003): ";
            std::getline(std::cin, id);
            std::cout << "  Full Name                : ";
            std::getline(std::cin, sName);
            std::cout << "  Email                    : ";
            std::getline(std::cin, sEmail);
            std::cout << "  Password                 : ";
            std::getline(std::cin, sPass);

            bool duplicate = false;
            for (int i = 0; i < students.getSize(); i++) {
                if (students[i].getUserID() == id ||
                    students[i].getEmail()  == sEmail) {
                    duplicate = true;
                    break;
                }
            }

            if (duplicate || id.empty() || sEmail.empty()) {
                std::cout << "  ✗ Duplicate ID/Email or empty field.\n";
            } else {
                Student s(id, sName, sEmail, sPass);
                FileManager::appendStudent(s);
                std::cout << "\n  ✓ Student " << sName << " registered!\n";
            }
        }
        else if (choice == 3) {
            // --- Search student by ID (Linear Search) ---
            DynamicArray<Student> students = FileManager::loadStudents();
            std::cout << "\n  Enter Student ID to search: ";
            std::string targetID;
            std::getline(std::cin, targetID);

            bool found = false;
            for (int i = 0; i < students.getSize(); i++) {
                if (students[i].getUserID() == targetID) {
                    found = true;
                    std::cout << "\n  --- Student Found ---\n";
                    std::cout << "  ID          : " << students[i].getUserID() << "\n";
                    std::cout << "  Name        : " << students[i].getName() << "\n";
                    std::cout << "  Email       : " << students[i].getEmail() << "\n";
                    std::cout << "  Exams Taken : " << students[i].getTotalExamsTaken() << "\n";
                    std::cout << "  Avg Score   : " << std::fixed << std::setprecision(1)
                              << students[i].getAverageScore() << "%\n";
                    break;
                }
            }
            if (!found) {
                std::cout << "  ✗ No student found with ID: " << targetID << "\n";
            }
        }
        else if (choice == 4) {
            // --- Remove student by ID ---
            DynamicArray<Student> students = FileManager::loadStudents();
            std::cout << "\n  Enter Student ID to remove: ";
            std::string targetID;
            std::getline(std::cin, targetID);

            int idx = -1;
            for (int i = 0; i < students.getSize(); i++) {
                if (students[i].getUserID() == targetID) {
                    idx = i;
                    break;
                }
            }

            if (idx == -1) {
                std::cout << "  ✗ Student ID not found.\n";
            } else {
                students.removeAt(idx);
                FileManager::saveStudents(students);
                std::cout << "\n  ✓ Student " << targetID << " removed.\n";
            }
        }
    }
}

// ============================================================
//  viewLeaderboard()
//  Uses our custom Max-Heap Leaderboard class to rank students.
// ============================================================
void Admin::viewLeaderboard() {
    DynamicArray<Student> students = FileManager::loadStudents();
    Leaderboard board(students);
    board.display();
}

// --------------------------------------------------------
//  Getters & Serialization
// --------------------------------------------------------
std::string Admin::getAdminLevel() const {
    return adminLevel;
}

std::string Admin::getPassword() const {
    return password;
}

std::string Admin::toFileString() const {
    return userID     + "|" +
           name       + "|" +
           email      + "|" +
           password   + "|" +
           adminLevel;
}

Admin::~Admin() {}
