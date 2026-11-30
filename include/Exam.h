#ifndef EXAM_H
#define EXAM_H

#include <QString>
#include "Array.h"

// Exam Class to Store Examination Details and Selected Questions
class Exam {
private:
    QString title;
    int duration;
    Array questions;

public:
    // Constructor
    Exam();

    // Set Examination Title and Duration
    void setDetails(QString examTitle, int durationMinutes);

    // Return Examination Title
    QString getTitle() const;

    // Return Examination Duration
    int getDuration() const;

    // Remove All Questions from the Current Examination
    void clearQuestions();

    // Add a Question to the Examination Array
    bool addQuestion(Question question);

    // Return a Question from the Examination
    Question getQuestion(int index) const;

    // Return the Number of Examination Questions
    int questionCount() const;

    // Shuffle the Examination Question Order
    void shuffleQuestions();
};

#endif
