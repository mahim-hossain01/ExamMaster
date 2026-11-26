// ============================================================
//  Student.h  —  Student class declaration (Phase 3 updated)
// ============================================================

#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"
#include "LinkedList.h"
#include "Result.h"

class Student : public User {
private:
    int    totalExamsTaken;
    double averageScore;

    // --------------------------------------------------------
    //  examHistory — a LinkedList of Result objects
    //  Newest result is at the front (pushFront strategy).
    //  This is loaded from file on demand in viewResults().
    // --------------------------------------------------------
    LinkedList<Result> examHistory;

public:
    // --------------------------------------------------------
    //  Default Constructor (required by DynamicArray<Student>)
    // --------------------------------------------------------
    Student();

    // --------------------------------------------------------
    //  Parameterized Constructor
    // --------------------------------------------------------
    Student(std::string id, std::string n, std::string e, std::string p);

    // --------------------------------------------------------
    //  Overrides from User (abstract)
    // --------------------------------------------------------
    void login()            override;
    void displayDashboard() override;

    // --------------------------------------------------------
    //  Exam functions — now REAL implementations (Phase 3)
    // --------------------------------------------------------
    void takeExam();        // Creates an Exam object and runs it
    void viewResults();     // Shows last 5 results from LinkedList
    void viewExamHistory(); // Shows full history from LinkedList

    // --------------------------------------------------------
    //  Getters
    // --------------------------------------------------------
    int         getTotalExamsTaken() const;
    double      getAverageScore()    const;
    std::string getPassword()        const;

    // --------------------------------------------------------
    //  Setters
    // --------------------------------------------------------
    void setTotalExamsTaken(int n);
    void setAverageScore(double avg);

    // --------------------------------------------------------
    //  Update stats after completing an exam
    //  Called right after Exam::run() returns a Result.
    // --------------------------------------------------------
    void recordExamResult(const Result& r);

    // --------------------------------------------------------
    //  File serialization
    // --------------------------------------------------------
    std::string toFileString() const;

    // --------------------------------------------------------
    //  Destructor
    // --------------------------------------------------------
    ~Student() override;
};

#endif // STUDENT_H
