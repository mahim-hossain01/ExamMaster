#ifndef RESULT_H
#define RESULT_H

#include <QString>
#include <QJsonObject>
#include <QVariantMap>
#include <QDateTime>
#include <QVector>
#include "Exam.h"

// Result Class to Store and Calculate Examination Results
class Result {
private:
    QString studentName;
    QString examTitle;
    QString dateTime;

    int score;
    int totalMarks;
    int correctCount;
    int totalQuestions;

public:
    // Constructor
    Result();

    // Calculate Student Score and Correct Answer Count
    void calculate(const Exam &exam, const QVector<int> &answers, QString student);

    // Convert Result Details into JSON Format
    QJsonObject toJson() const;

    // Create a Result Object from JSON Data
    static Result fromJson(const QJsonObject &object);

    // Convert Result Details into a Format that QML Can Read
    QVariantMap toVariantMap() const;
};

#endif
