// ============================================================
//  Exam.h  —  Controls a live exam session
//
//  PURPOSE:
//    When a student chooses "Take Exam", an Exam object is
//    created. It manages the entire flow:
//      1. Load questions from file
//      2. Shuffle them (optional)
//      3. Present each question
//      4. Collect and validate answer
//      5. Score the student
//      6. Return a Result object
//
//  LIFECYCLE:
//    Exam is created → run() called → Result returned → Exam destroyed
//    It is NOT stored anywhere. It is a "session" object.
// ============================================================

#ifndef EXAM_H
#define EXAM_H

#include <string>
#include "DynamicArray.h"
#include "Question.h"
#include "Result.h"

class Exam {
private:
    std::string         examOwnerID;    // The student taking this exam
    std::string         examOwnerName;  // Student's name
    DynamicArray<Question> questions;   // Questions for this session
    int                 questionCount;  // How many questions to ask
    int                 scoreObtained;  // Running score
    int                 maxScore;       // Maximum possible score
    int                 correctCount;   // Count of correct answers

    // --------------------------------------------------------
    //  shuffle()  —  Fisher-Yates shuffle algorithm
    //  Randomizes the order of questions so each exam is different.
    //
    //  ALGORITHM (easy to explain in a viva):
    //    For i from last index down to 1:
    //      Pick a random index j in range [0, i]
    //      Swap questions[i] with questions[j]
    //
    //  This guarantees every permutation is equally likely.
    // --------------------------------------------------------
    void shuffle();

    // --------------------------------------------------------
    //  getCurrentTimestamp()
    //  Returns current date/time as "YYYY-MM-DD HH:MM" string.
    // --------------------------------------------------------
    std::string getCurrentTimestamp() const;

    // --------------------------------------------------------
    //  displayProgress()
    //  Shows "Question 3 of 5" header during exam.
    // --------------------------------------------------------
    void displayProgress(int current, int total) const;

public:
    // --------------------------------------------------------
    //  Constructor
    //  Takes the student info and how many questions to ask.
    //  If numQuestions = 0, all available questions are used.
    // --------------------------------------------------------
    Exam(std::string ownerID, std::string ownerName, int numQuestions = 0);

    // --------------------------------------------------------
    //  run()  —  THE MAIN METHOD
    //  Executes the full exam session and returns a Result.
    //  Returns a Result with 0 score if no questions available.
    // --------------------------------------------------------
    Result run();
};

#endif // EXAM_H
