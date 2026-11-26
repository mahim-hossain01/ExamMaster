// ============================================================
//  FileManager.cpp  —  File I/O implementation
// ============================================================

#include "../include/FileManager.h"
#include "../include/Result.h"
#include <iostream>
#include <fstream>
#include <sstream>

// --------------------------------------------------------
//  Static constant file paths
//  "data/" prefix assumes the program runs from the
//  ExamMaster/ directory (where main.cpp lives).
// --------------------------------------------------------
const std::string FileManager::STUDENTS_FILE  = "data/students.txt";
const std::string FileManager::ADMINS_FILE    = "data/admins.txt";
const std::string FileManager::QUESTIONS_FILE = "data/questions.txt";
const std::string FileManager::RESULTS_FILE   = "data/results.txt";

// ============================================================
//  UTILITY
// ============================================================

bool FileManager::fileExists(const std::string& filename) {
    std::ifstream f(filename);
    return f.good();   // good() returns true if file opened successfully
}

// ============================================================
//  LOAD FUNCTIONS
//  Each reads a file line by line, parses each line using
//  the pipe '|' delimiter, and fills a DynamicArray.
// ============================================================

// --------------------------------------------------------
//  loadStudents()
//  File format per line: ID|NAME|EMAIL|PASSWORD|EXAMS|AVG
// --------------------------------------------------------
DynamicArray<Student> FileManager::loadStudents() {
    DynamicArray<Student> students;
    std::ifstream file(STUDENTS_FILE);

    if (!file.is_open()) {
        return students;   // Return empty array if file not found
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;  // Skip blank lines

        std::stringstream ss(line);
        std::string parts[6];
        int i = 0;

        while (std::getline(ss, parts[i], '|') && i < 6) i++;

        if (i < 4) continue;  // Skip malformed lines

        // Create a Student with ID, Name, Email, Password
        Student s(parts[0], parts[1], parts[2], parts[3]);

        // Set extra stats if they exist in the file
        if (i >= 6) {
            s.setTotalExamsTaken(std::stoi(parts[4]));
            s.setAverageScore(std::stod(parts[5]));
        }

        students.pushBack(s);
    }

    file.close();
    return students;
}

// --------------------------------------------------------
//  loadAdmins()
//  File format per line: ID|NAME|EMAIL|PASSWORD|LEVEL
// --------------------------------------------------------
DynamicArray<Admin> FileManager::loadAdmins() {
    DynamicArray<Admin> admins;
    std::ifstream file(ADMINS_FILE);

    if (!file.is_open()) return admins;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string parts[5];
        int i = 0;

        while (std::getline(ss, parts[i], '|') && i < 5) i++;

        if (i < 4) continue;

        std::string level = (i >= 5) ? parts[4] : "Admin";
        Admin a(parts[0], parts[1], parts[2], parts[3], level);
        admins.pushBack(a);
    }

    file.close();
    return admins;
}

// --------------------------------------------------------
//  loadQuestions()
//  Uses Question::fromFileString() for parsing.
// --------------------------------------------------------
DynamicArray<Question> FileManager::loadQuestions() {
    DynamicArray<Question> questions;
    std::ifstream file(QUESTIONS_FILE);

    if (!file.is_open()) return questions;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        Question q;
        if (q.fromFileString(line)) {
            questions.pushBack(q);
        }
    }

    file.close();
    return questions;
}

// ============================================================
//  SAVE FUNCTIONS  (full file rewrite)
// ============================================================

void FileManager::saveStudents(const DynamicArray<Student>& students) {
    std::ofstream file(STUDENTS_FILE);  // Opens and clears the file
    if (!file.is_open()) {
        std::cerr << "  ERROR: Could not open " << STUDENTS_FILE << "\n";
        return;
    }
    for (int i = 0; i < students.getSize(); i++) {
        file << students[i].toFileString() << "\n";
    }
    file.close();
}

void FileManager::saveAdmins(const DynamicArray<Admin>& admins) {
    std::ofstream file(ADMINS_FILE);
    if (!file.is_open()) {
        std::cerr << "  ERROR: Could not open " << ADMINS_FILE << "\n";
        return;
    }
    for (int i = 0; i < admins.getSize(); i++) {
        file << admins[i].toFileString() << "\n";
    }
    file.close();
}

void FileManager::saveQuestions(const DynamicArray<Question>& questions) {
    std::ofstream file(QUESTIONS_FILE);
    if (!file.is_open()) {
        std::cerr << "  ERROR: Could not open " << QUESTIONS_FILE << "\n";
        return;
    }
    for (int i = 0; i < questions.getSize(); i++) {
        file << questions[i].toFileString() << "\n";
    }
    file.close();
}

// ============================================================
//  APPEND FUNCTIONS  (add one record without rewriting file)
// ============================================================

void FileManager::appendStudent(const Student& s) {
    std::ofstream file(STUDENTS_FILE, std::ios::app);  // app = append mode
    if (file.is_open()) {
        file << s.toFileString() << "\n";
        file.close();
    }
}

void FileManager::appendAdmin(const Admin& a) {
    std::ofstream file(ADMINS_FILE, std::ios::app);
    if (file.is_open()) {
        file << a.toFileString() << "\n";
        file.close();
    }
}

void FileManager::appendQuestion(const Question& q) {
    std::ofstream file(QUESTIONS_FILE, std::ios::app);
    if (file.is_open()) {
        file << q.toFileString() << "\n";
        file.close();
    }
}

// ============================================================
//  seedDefaultData()
//  Creates starter data files if they don't exist.
//  This way the program works out of the box on first run.
// ============================================================
void FileManager::seedDefaultData() {

    // --- Seed admins.txt ---
    if (!fileExists(ADMINS_FILE)) {
        std::ofstream f(ADMINS_FILE);
        // Format: ID|NAME|EMAIL|PASSWORD|LEVEL
        f << "ADM001|Prof. Hasan|hasan@uni.edu|admin123|Super Admin\n";
        f << "ADM002|Dr. Fatima|fatima@uni.edu|admin456|Moderator\n";
        f.close();
        std::cout << "  [Setup] Created admins.txt with default data.\n";
    }

    // --- Seed students.txt ---
    if (!fileExists(STUDENTS_FILE)) {
        std::ofstream f(STUDENTS_FILE);
        // Format: ID|NAME|EMAIL|PASSWORD|EXAMS_TAKEN|AVG_SCORE
        f << "STU001|Alice Rahman|alice@uni.edu|pass123|0|0.0\n";
        f << "STU002|Bob Karim|bob@uni.edu|pass456|0|0.0\n";
        f.close();
        std::cout << "  [Setup] Created students.txt with default data.\n";
    }

    // --- Seed questions.txt ---
    if (!fileExists(QUESTIONS_FILE)) {
        std::ofstream f(QUESTIONS_FILE);
        // Format: ID|TEXT|OPT_A|OPT_B|OPT_C|OPT_D|CORRECT|POINTS|CATEGORY
        f << "Q001|What does OOP stand for?|Object Oriented Programming|Only One Program|Open Object Process|Optional Output Param|1|10|OOP\n";
        f << "Q002|Which is NOT a data structure?|Array|Stack|Compiler|Queue|3|10|Data Structures\n";
        f << "Q003|What is a constructor in C++?|A function that destroys objects|A special function called when an object is created|A type of loop|A pointer type|2|10|C++ Basics\n";
        f << "Q004|What does 'virtual' keyword do in C++?|Makes a variable constant|Enables runtime polymorphism|Allocates heap memory|Creates a new thread|2|15|OOP\n";
        f << "Q005|Which data structure uses LIFO order?|Queue|Array|Stack|Linked List|3|10|Data Structures\n";
        f.close();
        std::cout << "  [Setup] Created questions.txt with 5 sample questions.\n";
    }
}

// ============================================================
//  FileManager — Result functions (Phase 3 additions)
// ============================================================

// --------------------------------------------------------
//  loadResults()  —  loads ALL results from results.txt
// --------------------------------------------------------
DynamicArray<Result> FileManager::loadResults() {
    DynamicArray<Result> results;
    std::ifstream file(RESULTS_FILE);
    if (!file.is_open()) return results;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        Result r;
        if (r.fromFileString(line)) {
            results.pushBack(r);
        }
    }
    file.close();
    return results;
}

// --------------------------------------------------------
//  loadResultsForStudent()
//  Filters results.txt to only return results for one student.
// --------------------------------------------------------
DynamicArray<Result> FileManager::loadResultsForStudent(const std::string& studentID) {
    DynamicArray<Result> all    = loadResults();
    DynamicArray<Result> mine;

    for (int i = 0; i < all.getSize(); i++) {
        if (all[i].getStudentID() == studentID) {
            mine.pushBack(all[i]);
        }
    }
    return mine;
}

// --------------------------------------------------------
//  appendResult()  —  add one Result to results.txt
// --------------------------------------------------------
void FileManager::appendResult(const Result& r) {
    std::ofstream file(RESULTS_FILE, std::ios::app);
    if (file.is_open()) {
        file << r.toFileString() << "\n";
        file.close();
    }
}
