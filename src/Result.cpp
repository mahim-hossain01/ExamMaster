#include "Result.h"

// Result Constructor: Initialize All Result Values
Result::Result() {
    score = 0;
    totalMarks = 0;
    correctCount = 0;
    totalQuestions = 0;
}

// Calculate Examination Score for the Student
void Result::calculate(const Exam &exam, const QVector<int> &answers, QString student) {
    studentName = student;
    examTitle = exam.getTitle();
    dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm");

    score = 0;
    totalMarks = 0;
    correctCount = 0;
    totalQuestions = exam.questionCount();

    // Check Each Answer and Add Marks for Correct Responses
    for (int i = 0; i < exam.questionCount(); i++) {
        Question question = exam.getQuestion(i);

        // Add the Question Marks to the Total Marks
        totalMarks += question.marks;

        // Check Whether the Student Selected the Correct Option
        if (i < answers.size() && answers[i] == question.correctIndex) {
            score += question.marks;
            correctCount++;
        }
    }
}

// Convert Result Details into a JSON Object
QJsonObject Result::toJson() const {
    QJsonObject object;

    object["studentName"] = studentName;
    object["examTitle"] = examTitle;
    object["dateTime"] = dateTime;
    object["score"] = score;
    object["totalMarks"] = totalMarks;
    object["correctCount"] = correctCount;
    object["totalQuestions"] = totalQuestions;

    return object;
}

// Read JSON Values and Create a Result Object
Result Result::fromJson(const QJsonObject &object) {
    Result result;

    result.studentName = object["studentName"].toString();
    result.examTitle = object["examTitle"].toString();
    result.dateTime = object["dateTime"].toString();
    result.score = object["score"].toInt();
    result.totalMarks = object["totalMarks"].toInt();
    result.correctCount = object["correctCount"].toInt();
    result.totalQuestions = object["totalQuestions"].toInt();

    return result;
}

// Convert Result Details into QVariantMap for the QML Interface
QVariantMap Result::toVariantMap() const {
    QVariantMap map;

    map["studentName"] = studentName;
    map["examTitle"] = examTitle;
    map["dateTime"] = dateTime;
    map["score"] = score;
    map["totalMarks"] = totalMarks;
    map["correctCount"] = correctCount;
    map["totalQuestions"] = totalQuestions;

    return map;
}
