// ============================================================
//  Question.h  —  MCQ Question class declaration
//
//  PURPOSE:
//    Represents one multiple-choice question in the system.
//    An admin creates questions; students answer them.
//
//  DATA STORED PER QUESTION:
//    - A unique question ID
//    - The question text
//    - 4 options (A, B, C, D)
//    - The correct option (1–4)
//    - Points awarded for a correct answer
//    - Category/topic tag (e.g., "Data Structures", "OOP")
// ============================================================

#ifndef QUESTION_H
#define QUESTION_H

#include <string>

class Question {
private:
    std::string questionID;
    std::string questionText;
    std::string options[4];    // Fixed-size array: options[0]=A, [1]=B, [2]=C, [3]=D
    int         correctOption; // 1, 2, 3, or 4 (maps to A, B, C, D)
    int         points;        // Score for a correct answer (default: 10)
    std::string category;      // Topic tag

public:
    // --------------------------------------------------------
    //  Default Constructor
    //  Needed when creating DynamicArray<Question> (the array
    //  constructor calls the default constructor for each slot).
    // --------------------------------------------------------
    Question();

    // --------------------------------------------------------
    //  Parameterized Constructor
    // --------------------------------------------------------
    Question(std::string id,
             std::string text,
             std::string optA,
             std::string optB,
             std::string optC,
             std::string optD,
             int         correct,
             int         pts      = 10,
             std::string category = "General");

    // --------------------------------------------------------
    //  Display function
    //  Shows the question nicely formatted in the console.
    //  'showAnswer' = true reveals the correct answer (for admin).
    // --------------------------------------------------------
    void display(bool showAnswer = false) const;

    // --------------------------------------------------------
    //  Getters
    // --------------------------------------------------------
    std::string getQuestionID()   const;
    std::string getQuestionText() const;
    std::string getOption(int i)  const;  // i = 0,1,2,3
    int         getCorrectOption()const;
    int         getPoints()       const;
    std::string getCategory()     const;

    // --------------------------------------------------------
    //  Setters
    // --------------------------------------------------------
    void setQuestionText(std::string text);
    void setOption(int i, std::string opt);
    void setCorrectOption(int opt);
    void setPoints(int pts);
    void setCategory(std::string cat);

    // --------------------------------------------------------
    //  File serialization helpers
    //  toFileString()   → converts a Question to one file line
    //  fromFileString() → parses one file line back into a Question
    //  Format: ID|TEXT|OPT_A|OPT_B|OPT_C|OPT_D|CORRECT|POINTS|CATEGORY
    // --------------------------------------------------------
    std::string toFileString()   const;
    bool        fromFileString(const std::string& line);
};

#endif // QUESTION_H
