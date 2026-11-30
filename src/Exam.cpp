#include "Exam.h"

// Exam Constructor: Set Default Examination Details
Exam::Exam() {
    title = "General Knowledge Examination";
    duration = 10;
}

// Set Examination Title and Duration
void Exam::setDetails(QString examTitle, int durationMinutes) {
    title = examTitle;
    duration = durationMinutes;
}

// Return Examination Title
QString Exam::getTitle() const {
    return title;
}

// Return Examination Duration
int Exam::getDuration() const {
    return duration;
}

// Remove All Questions from the Current Examination
void Exam::clearQuestions() {
    questions.clear();
}

// Add One Question to the Examination
bool Exam::addQuestion(Question question) {
    return questions.insert(question);
}

// Return a Question from the Examination
Question Exam::getQuestion(int index) const {
    return questions.get(index);
}

// Return the Number of Examination Questions
int Exam::questionCount() const {
    return questions.getSize();
}

// Shuffle the Order of Examination Questions
void Exam::shuffleQuestions() {
    questions.shuffle();
}
