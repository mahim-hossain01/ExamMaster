#include "Question.h"
#include <QJsonArray>

// Question Constructor: Set Default Values
Question::Question() {
    id = 0;
    correctIndex = 0;
    marks = 1;
}

// Convert Question Details into QVariantMap for the QML Interface
QVariantMap Question::toVariantMap() const {
    QVariantMap map;

    map["id"] = id;
    map["text"] = text;
    map["options"] = options;
    map["correctIndex"] = correctIndex;
    map["marks"] = marks;

    return map;
}

// Convert Question Details into a JSON Object
QJsonObject Question::toJson() const {
    QJsonObject object;

    object["id"] = id;
    object["text"] = text;

    // Store All Options in a JSON Array
    QJsonArray array;

    for (int i = 0; i < options.size(); i++) {
        array.append(options[i]);
    }

    object["options"] = array;
    object["correctIndex"] = correctIndex;
    object["marks"] = marks;

    return object;
}

// Read JSON Values and Create a Question Object
Question Question::fromJson(const QJsonObject &object) {
    Question question;

    question.id = object["id"].toInt();
    question.text = object["text"].toString();

    // Read Each Option from the JSON Array
    QJsonArray array = object["options"].toArray();

    for (int i = 0; i < array.size(); i++) {
        question.options.append(array[i].toString());
    }

    question.correctIndex = object["correctIndex"].toInt();
    question.marks = object["marks"].toInt(1);

    return question;
}
