// ============================================================
//  Student.cpp  —  Phase 3 updated implementation
// ============================================================

#include "../include/Student.h"
#include "../include/Exam.h"
#include "../include/FileManager.h"
#include <iostream>
#include <iomanip>

// --------------------------------------------------------
//  Default Constructor
// --------------------------------------------------------
Student::Student()
    : User(), totalExamsTaken(0), averageScore(0.0)
{}

// --------------------------------------------------------
//  Parameterized Constructor
// --------------------------------------------------------
Student::Student(std::string id, std::string n,
                 std::string e, std::string p)
    : User(id, n, e, p),
      totalExamsTaken(0),
      averageScore(0.0)
{}

// --------------------------------------------------------
//  login()
// --------------------------------------------------------
void Student::login() {
    std::cout << "\n  [Student Login]\n";
    std::cout << "  Welcome, " << name << "!\n";
    std::cout << "  Student ID : " << userID << "\n";
    std::cout << "  Email      : " << email  << "\n";
}

// --------------------------------------------------------
//  displayDashboard()
// --------------------------------------------------------
void Student::displayDashboard() {
    std::cout << "\n";
    std::cout << "  =========================================\n";
    std::cout << "       STUDENT DASHBOARD\n";
    std::cout << "  =========================================\n";
    std::cout << "  Name            : " << name            << "\n";
    std::cout << "  ID              : " << userID          << "\n";
    std::cout << "  Exams Taken     : " << totalExamsTaken << "\n";
    std::cout << "  Average Score   : " << std::fixed
              << std::setprecision(1)   << averageScore    << "%\n";
    std::cout << "  -----------------------------------------\n";
    std::cout << "  [1] Take Exam\n";
    std::cout << "  [2] View Results\n";
    std::cout << "  [3] View Exam History\n";
    std::cout << "  [0] Logout\n";
    std::cout << "  =========================================\n";
}

// ============================================================
//  takeExam()
//  Creates an Exam session, runs it, records the result.
// ============================================================
void Student::takeExam() {
    std::cout << "\n  =========================================\n";
    std::cout << "       SELECT EXAM MODE\n";
    std::cout << "  =========================================\n";
    std::cout << "  [1] Full Exam (all questions)\n";
    std::cout << "  [2] Quick Quiz (5 questions)\n";
    std::cout << "  [0] Cancel\n";
    std::cout << "  Your choice: ";

    int choice;
    while (!(std::cin >> choice) || choice < 0 || choice > 2) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "  Enter 0, 1, or 2: ";
    }
    std::cin.ignore(1000, '\n');

    if (choice == 0) {
        std::cout << "\n  Exam cancelled.\n";
        return;
    }

    int numQ = (choice == 2) ? 5 : 0;  // 0 = all questions

    // Create an Exam session for this student
    Exam exam(userID, name, numQ);

    // Run the exam — get back a Result
    Result result = exam.run();

    // Only record if exam actually had questions
    if (result.getTotalQuestions() > 0) {
        recordExamResult(result);
    }

    std::cout << "\n  Press ENTER to return to dashboard...";
    std::cin.get();
}

// ============================================================
//  viewResults()
//  Loads this student's results from file into the LinkedList,
//  then shows the most recent 5.
// ============================================================
void Student::viewResults() {
    std::cout << "\n  =========================================\n";
    std::cout << "       MY RECENT RESULTS\n";
    std::cout << "  =========================================\n";

    // Load results for this student from file
    DynamicArray<Result> fromFile = FileManager::loadResultsForStudent(userID);

    if (fromFile.isEmpty()) {
        std::cout << "\n  You haven't taken any exams yet.\n";
        return;
    }

    // Rebuild the LinkedList (newest first — data is stored oldest first in file)
    examHistory.clear();
    for (int i = fromFile.getSize() - 1; i >= 0; i--) {
        examHistory.pushBack(fromFile[i]);
    }

    // Show up to 5 most recent
    int showCount = std::min(5, examHistory.getSize());
    std::cout << "  Showing last " << showCount << " result(s):\n\n";
    for (int i = 0; i < showCount; i++) {
        examHistory.get(i).display(false);  // compact view
    }
}

// ============================================================
//  viewExamHistory()
//  Shows ALL results for this student from the LinkedList.
// ============================================================
void Student::viewExamHistory() {
    std::cout << "\n  =========================================\n";
    std::cout << "       FULL EXAM HISTORY\n";
    std::cout << "  =========================================\n";

    DynamicArray<Result> fromFile = FileManager::loadResultsForStudent(userID);

    if (fromFile.isEmpty()) {
        std::cout << "\n  No exam history found.\n";
        return;
    }

    // Rebuild LinkedList (newest first)
    examHistory.clear();
    for (int i = fromFile.getSize() - 1; i >= 0; i--) {
        examHistory.pushBack(fromFile[i]);
    }

    std::cout << "  Total exams taken: " << examHistory.getSize() << "\n\n";

    // Show ALL results
    for (int i = 0; i < examHistory.getSize(); i++) {
        std::cout << "  #" << (i + 1) << "  ";
        examHistory.get(i).display(false);
    }
}

// ============================================================
//  recordExamResult()
//  Called right after exam finishes. Updates running stats
//  and saves the updated student record back to file.
// ============================================================
void Student::recordExamResult(const Result& r) {
    // Push new result to front of history list
    examHistory.pushFront(r);

    // Recalculate running stats
    totalExamsTaken++;

    // Weighted running average:
    // newAvg = ((oldAvg * (n-1)) + newPct) / n
    double newPct  = r.getPercentage();
    averageScore   = ((averageScore * (totalExamsTaken - 1)) + newPct)
                     / totalExamsTaken;

    // Save updated student back to file (full rewrite of students.txt)
    DynamicArray<Student> allStudents = FileManager::loadStudents();
    for (int i = 0; i < allStudents.getSize(); i++) {
        if (allStudents[i].getUserID() == userID) {
            allStudents[i].setTotalExamsTaken(totalExamsTaken);
            allStudents[i].setAverageScore(averageScore);
            break;
        }
    }
    FileManager::saveStudents(allStudents);
}

// --------------------------------------------------------
//  Getters
// --------------------------------------------------------
int         Student::getTotalExamsTaken() const { return totalExamsTaken; }
double      Student::getAverageScore()    const { return averageScore;     }
std::string Student::getPassword()        const { return password;         }

// --------------------------------------------------------
//  Setters
// --------------------------------------------------------
void Student::setTotalExamsTaken(int n)    { totalExamsTaken = n;   }
void Student::setAverageScore(double avg)  { averageScore    = avg; }

// --------------------------------------------------------
//  toFileString()
// --------------------------------------------------------
std::string Student::toFileString() const {
    return userID   + "|" +
           name     + "|" +
           email    + "|" +
           password + "|" +
           std::to_string(totalExamsTaken) + "|" +
           std::to_string(averageScore);
}

// --------------------------------------------------------
//  Destructor
// --------------------------------------------------------
Student::~Student() {}
