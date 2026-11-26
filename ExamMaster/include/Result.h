// ============================================================
//  Result.h  —  Stores the outcome of one exam attempt
//
//  PURPOSE:
//    After a student finishes an exam, we create a Result object
//    that records: who took it, when, how many questions,
//    how many were correct, and the final score.
//
//  This is the "payload" stored inside each LinkedList node.
// ============================================================

#ifndef RESULT_H
#define RESULT_H

#include <string>

class Result {
private:
    std::string resultID;        // Unique ID: "STU001_20261126_1"
    std::string studentID;       // Which student
    std::string studentName;     // For easy display (avoid re-lookup)
    std::string examDate;        // "YYYY-MM-DD HH:MM" formatted string
    int         totalQuestions;  // How many questions were in the exam
    int         correctAnswers;  // How many the student got right
    int         scoreObtained;   // Actual points earned
    int         maxScore;        // Maximum possible points
    double      percentage;      // scoreObtained / maxScore * 100

public:
    // --------------------------------------------------------
    //  Default Constructor (required by DynamicArray)
    // --------------------------------------------------------
    Result();

    // --------------------------------------------------------
    //  Parameterized Constructor
    // --------------------------------------------------------
    Result(std::string rid, std::string sid, std::string sName,
           std::string date, int totalQ, int correct,
           int scored, int maxS);

    // --------------------------------------------------------
    //  Display — shows the result in a formatted summary box
    //  'detailed' = true shows a full breakdown
    // --------------------------------------------------------
    void display(bool detailed = false) const;

    // --------------------------------------------------------
    //  Grade helper — returns "A", "B", "C", "D", or "F"
    //  based on percentage
    // --------------------------------------------------------
    std::string getGrade() const;

    // --------------------------------------------------------
    //  Getters
    // --------------------------------------------------------
    std::string getResultID()      const;
    std::string getStudentID()     const;
    std::string getStudentName()   const;
    std::string getExamDate()      const;
    int         getTotalQuestions()const;
    int         getCorrectAnswers()const;
    int         getScoreObtained() const;
    int         getMaxScore()      const;
    double      getPercentage()    const;

    // --------------------------------------------------------
    //  File serialization
    //  Format: RID|SID|SNAME|DATE|TOTAL_Q|CORRECT|SCORED|MAX|PCT
    // --------------------------------------------------------
    std::string toFileString()             const;
    bool        fromFileString(const std::string& line);
};

#endif // RESULT_H
