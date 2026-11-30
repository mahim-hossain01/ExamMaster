#ifndef QUESTION_H
#define QUESTION_H

#include <QString>
#include <QStringList>
#include <QVariantMap>
#include <QJsonObject>

// Structure to Store One Multiple Choice Question
struct Question {
    int id;
    QString text;
    QStringList options;
    int correctIndex;
    int marks;

    // Constructor
    Question();

    // Convert Question Data into a Format that QML Can Read
    QVariantMap toVariantMap() const;

    // Convert Question Data into JSON Format
    QJsonObject toJson() const;

    // Create a Question Object from JSON Data
    static Question fromJson(const QJsonObject &object);
};

#endif
