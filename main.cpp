// Qt Libraries Required for the Desktop Application
#include <QGuiApplication>
#include <QCoreApplication>
#include <QObject>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QVariantList>
#include <QList>
#include <QStringList>
#include <QVector>

#include "Question.h"
#include "LinkedList.h"
#include "Stack.h"
#include "Exam.h"
#include "Result.h"

// AppController Connects the C++ Data Structures with the QML Interface
class AppController : public QObject {
    Q_OBJECT

    // Properties that QML Can Read from the C++ Application
    Q_PROPERTY(QString userRole READ userRole NOTIFY userChanged)
    Q_PROPERTY(QString userName READ userName NOTIFY userChanged)
    Q_PROPERTY(QVariantList questions READ questions NOTIFY questionsChanged)
    Q_PROPERTY(QVariantList results READ results NOTIFY resultsChanged)
    Q_PROPERTY(int questionCount READ questionCount NOTIFY questionsChanged)
    Q_PROPERTY(QString examTitle READ examTitle NOTIFY examChanged)
    Q_PROPERTY(int examDuration READ examDuration NOTIFY examChanged)
    Q_PROPERTY(QVariantMap currentQuestion READ currentQuestion NOTIFY sessionChanged)
    Q_PROPERTY(int currentQuestionIndex READ currentQuestionIndex NOTIFY sessionChanged)
    Q_PROPERTY(int examQuestionCount READ examQuestionCount NOTIFY sessionChanged)
    Q_PROPERTY(int currentAnswer READ currentAnswer NOTIFY sessionChanged)
    Q_PROPERTY(QVariantList answersList READ answersList NOTIFY sessionChanged)
    Q_PROPERTY(bool examActive READ examActive NOTIFY sessionChanged)
    Q_PROPERTY(QVariantMap lastResult READ lastResult NOTIFY resultsChanged)

public:

    // Constructor: Prepare Data Storage and Load Existing Application Data
    AppController() {
        m_userRole = "";
        m_userName = "";
        currentIndex = 0;
        m_examActive = false;
        nextQuestionId = 1;

        // Create the Data Folder beside the Application Executable
        dataDirectory = QCoreApplication::applicationDirPath() + "/data";
        QDir().mkpath(dataDirectory);

        // Load Saved Application Data
        loadQuestions();
        loadExamSettings();
        loadResults();

        // Add Sample Questions if the Question Bank is Empty
        if (questionBank.countQuestions() == 0) {
            addSampleQuestions();
        }
    }

    // Return the Current User Role
    QString userRole() const {
        return m_userRole;
    }

    // Return the Current User Name
    QString userName() const {
        return m_userName;
    }

    // Convert All Questions into a List that QML Can Display
    QVariantList questions() const {
        QVariantList list;
        QList<Question> all = questionBank.getAllQuestions();

        for (int i = 0; i < all.size(); i++) {
            list.append(all[i].toVariantMap());
        }

        return list;
    }

    // Convert All Results into a List that QML Can Display
    QVariantList results() const {
        QVariantList list;

        for (int i = 0; i < resultHistory.size(); i++) {
            list.append(resultHistory[i].toVariantMap());
        }

        return list;
    }

    // Return the Number of Questions in the Question Bank
    int questionCount() const {
        return questionBank.countQuestions();
    }

    // Return Examination Title
    QString examTitle() const {
        return exam.getTitle();
    }

    // Return Examination Duration
    int examDuration() const {
        return exam.getDuration();
    }

    // Return the Current Question Index
    int currentQuestionIndex() const {
        return currentIndex;
    }

    // Return the Total Number of Questions in the Current Examination
    int examQuestionCount() const {
        return exam.questionCount();
    }

    // Check Whether an Examination is Active
    bool examActive() const {
        return m_examActive;
    }

    // Return the Student's Answer for the Current Question
    int currentAnswer() const {
        if (currentIndex < 0 || currentIndex >= answers.size()) {
            return -1;
        }

        return answers[currentIndex];
    }

    // Return All Student Answers for the Question Navigator
    QVariantList answersList() const {
        QVariantList list;

        for (int i = 0; i < answers.size(); i++) {
            list.append(answers[i]);
        }

        return list;
    }

    // Return the Current Examination Question
    QVariantMap currentQuestion() const {
        if (!m_examActive || currentIndex < 0 ||
            currentIndex >= exam.questionCount()) {
            return QVariantMap();
        }

        return exam.getQuestion(currentIndex).toVariantMap();
    }

    // Return the Latest Examination Result
    QVariantMap lastResult() const {
        if (resultHistory.isEmpty()) {
            return QVariantMap();
        }

        return resultHistory.last().toVariantMap();
    }

    // Check Login Details and Set the User Role
    Q_INVOKABLE bool login(QString username, QString password) {

        // Check Administrator Login
        if (username == "admin" && password == "admin123") {
            m_userName = "Administrator";
            m_userRole = "admin";
        }

        // Check Student Login
        else if (username == "student" && password == "student123") {
            m_userName = "Student";
            m_userRole = "student";
        }

        // Return False if Login Details are Incorrect
        else {
            return false;
        }

        emit userChanged();
        return true;
    }

    // Log Out the Current User
    Q_INVOKABLE void logout() {
        m_userName = "";
        m_userRole = "";
        m_examActive = false;

        emit userChanged();
        emit sessionChanged();
    }

    // Validate and Add a New Question to the Question Bank
    Q_INVOKABLE bool addQuestion(QString text, QVariantList options,
                                 int correctIndex, int marks) {

        // Check Question Text, Options, Correct Answer and Marks
        if (text.trimmed().isEmpty() || options.size() != 4 ||
            correctIndex < 0 || correctIndex > 3 || marks < 1) {
            return false;
        }

        // Reset ID Counter if the Question Bank is Empty
        if (questionBank.countQuestions() == 0) {
            nextQuestionId = 1;
        }

        // Create a New Question Object
        Question question;
        question.id = nextQuestionId++;
        question.text = text.trimmed();

        // Store the Four Answer Options
        for (int i = 0; i < options.size(); i++) {
            QString option = options[i].toString().trimmed();

            if (option.isEmpty()) {
                return false;
            }

            question.options.append(option);
        }

        question.correctIndex = correctIndex;
        question.marks = marks;

        // Insert the Question into the Linked List
        questionBank.insertAtTail(question);

        // Save the Updated Question Bank
        saveQuestions();

        emit questionsChanged();
        return true;
    }

    // Validate and Update an Existing Question
    Q_INVOKABLE bool updateQuestion(int id, QString text, QVariantList options,
                                    int correctIndex, int marks) {

        // Check Question Details
        if (text.trimmed().isEmpty() || options.size() != 4 ||
            correctIndex < 0 || correctIndex > 3 || marks < 1) {
            return false;
        }

        // Create an Updated Question Object
        Question question;
        question.id = id;
        question.text = text.trimmed();

        // Store the Four Updated Options
        for (int i = 0; i < options.size(); i++) {
            QString option = options[i].toString().trimmed();

            if (option.isEmpty()) {
                return false;
            }

            question.options.append(option);
        }

        question.correctIndex = correctIndex;
        question.marks = marks;

        // Update the Question in the Linked List
        if (!questionBank.updateQuestion(id, question)) {
            return false;
        }

        saveQuestions();
        emit questionsChanged();
        return true;
    }

    // Delete a Question from the Question Bank
    Q_INVOKABLE void deleteQuestion(int id) {

        // Delete the Question and Save the Updated List
        if (questionBank.deleteQuestion(id)) {
            if (questionBank.countQuestions() == 0) {
                nextQuestionId = 1;
            }
            saveQuestions();
            emit questionsChanged();
        }
    }

    // Delete Multiple Selected Questions from the Question Bank
    Q_INVOKABLE void deleteQuestions(const QVariantList &ids) {
        bool deletedAny = false;

        for (int i = 0; i < ids.size(); i++) {
            if (questionBank.deleteQuestion(ids[i].toInt())) {
                deletedAny = true;
            }
        }

        if (deletedAny) {
            if (questionBank.countQuestions() == 0) {
                nextQuestionId = 1;
            }
            saveQuestions();
            emit questionsChanged();
        }
    }

    // Save Examination Title and Duration
    Q_INVOKABLE bool configureExam(QString title, int durationMinutes) {

        // Check Whether the Examination Details are Valid
        if (title.trimmed().isEmpty() || durationMinutes < 1) {
            return false;
        }

        exam.setDetails(title.trimmed(), durationMinutes);
        saveExamSettings();

        emit examChanged();
        return true;
    }

    // Prepare the Examination, Copy Questions and Shuffle Their Order
    Q_INVOKABLE bool startExam() {

        // Do Not Start an Examination if There are No Questions
        if (questionBank.countQuestions() == 0) {
            return false;
        }

        // Clear Questions from the Previous Examination
        exam.clearQuestions();

        // Get All Questions from the Question Bank
        QList<Question> all = questionBank.getAllQuestions();

        // Insert Questions into the Examination Array
        for (int i = 0; i < all.size(); i++) {
            if (!exam.addQuestion(all[i])) {
                return false;
            }
        }

        // Shuffle the Question Order
        exam.shuffleQuestions();

        // Set All Student Answers to -1 (Not Answered)
        answers.clear();

        for (int i = 0; i < exam.questionCount(); i++) {
            answers.append(-1);
        }

        // Clear Previous Answer History and Start from the First Question
        answerHistory.clear();
        currentIndex = 0;
        m_examActive = true;

        emit sessionChanged();
        return true;
    }

    // Save the Student's Selected Answer
    Q_INVOKABLE void selectAnswer(int optionIndex) {

        // Check Whether the Examination and Answer Option are Valid
        if (!m_examActive || optionIndex < 0 || optionIndex > 3 ||
            currentIndex < 0 || currentIndex >= answers.size()) {
            return;
        }

        // Store the Previous Answer
        int oldAnswer = answers[currentIndex];

        // Continue Only if the Student Changed the Answer
        if (oldAnswer != optionIndex) {

            // Save the Previous Answer in Stack if It Was Already Answered
            if (oldAnswer != -1) {
                AnswerRecord record;
                record.questionIndex = currentIndex;
                record.previousAnswer = oldAnswer;

                answerHistory.push(record);
            }

            // Update the Current Answer
            answers[currentIndex] = optionIndex;

            emit sessionChanged();
        }
    }

    // Restore the Previous Answer Using the Stack
    Q_INVOKABLE bool undoAnswerChange() {
        AnswerRecord record;

        // Remove the Latest Answer Record from Stack
        if (!answerHistory.pop(record)) {
            return false;
        }

        // Restore the Previous Answer at Its Question Position
        if (record.questionIndex >= 0 && record.questionIndex < answers.size()) {
            answers[record.questionIndex] = record.previousAnswer;

            emit sessionChanged();
            return true;
        }

        return false;
    }

    // Move to the Next Examination Question
    Q_INVOKABLE void nextQuestion() {
        if (currentIndex < exam.questionCount() - 1) {
            currentIndex++;
            emit sessionChanged();
        }
    }

    // Move to the Previous Examination Question
    Q_INVOKABLE void previousQuestion() {
        if (currentIndex > 0) {
            currentIndex--;
            emit sessionChanged();
        }
    }

    // Jump Directly to a Specific Examination Question
    Q_INVOKABLE void goToQuestion(int index) {
        if (m_examActive && index >= 0 && index < exam.questionCount() && index != currentIndex) {
            currentIndex = index;
            emit sessionChanged();
        }
    }

    // Calculate, Save and Finish the Examination
    Q_INVOKABLE void submitExam() {

        // Do Not Submit if the Examination is Already Finished
        if (!m_examActive) {
            return;
        }

        // Calculate the Student's Result
        Result result;
        result.calculate(exam, answers, m_userName);

        // Store and Save the Result
        resultHistory.append(result);
        saveResults();

        // Finish the Examination and Clear Answer History
        m_examActive = false;
        answerHistory.clear();

        emit resultsChanged();
        emit sessionChanged();
    }

signals:

    // Signals Inform QML When Application Data Changes
    void userChanged();
    void questionsChanged();
    void examChanged();
    void sessionChanged();
    void resultsChanged();

private:

    // Application Data and Data Structure Objects
    QString m_userRole;
    QString m_userName;
    QString dataDirectory;

    LinkedList questionBank;
    Exam exam;
    Stack answerHistory;

    QVector<int> answers;
    QList<Result> resultHistory;

    int currentIndex;
    int nextQuestionId;
    bool m_examActive;

    // Return the Location of Each JSON Data File
    QString questionsFile() const {
        return dataDirectory + "/questions.json";
    }

    QString examFile() const {
        return dataDirectory + "/exam.json";
    }

    QString resultsFile() const {
        return dataDirectory + "/results.json";
    }

    // Create One Sample Question and Add It to the Question Bank
    void addDefaultQuestion(int id, QString text, QStringList options,
                            int correct, int marks) {
        Question question;

        question.id = id;
        question.text = text;
        question.options = options;
        question.correctIndex = correct;
        question.marks = marks;

        questionBank.insertAtTail(question);

        // Update the Next Question ID
        if (id >= nextQuestionId) {
            nextQuestionId = id + 1;
        }
    }

    // Add Sample Questions When the Question Bank is Empty
    void addSampleQuestions() {
        addDefaultQuestion(
            1,
            "Which data structure follows LIFO?",
            {"Stack", "Queue", "Array", "Tree"},
            0,
            1
        );

        addDefaultQuestion(
            2,
            "Which data structure stores elements in linked nodes?",
            {"Array", "Linked List", "Integer", "String"},
            1,
            1
        );

        addDefaultQuestion(
            3,
            "What is the index of the first element in a C++ array?",
            {"1", "-1", "0", "2"},
            2,
            1
        );

        addDefaultQuestion(
            4,
            "Which operation removes the top Stack element?",
            {"Push", "Peek", "Display", "Pop"},
            3,
            1
        );

        addDefaultQuestion(
            5,
            "Which keyword allocates memory dynamically in C++?",
            {"new", "make", "create", "alloc"},
            0,
            1
        );

        saveQuestions();
    }

    // Read Saved Questions from the JSON File
    void loadQuestions() {
        QFile file(questionsFile());

        if (!file.open(QIODevice::ReadOnly)) {
            return;
        }

        QJsonArray array = QJsonDocument::fromJson(file.readAll()).array();

        // Read Each Question and Insert It into the Linked List
        for (int i = 0; i < array.size(); i++) {
            Question question = Question::fromJson(array[i].toObject());

            questionBank.insertAtTail(question);

            if (question.id >= nextQuestionId) {
                nextQuestionId = question.id + 1;
            }
        }
    }

    // Save All Questions into the JSON File
    void saveQuestions() {
        QJsonArray array;
        QList<Question> all = questionBank.getAllQuestions();

        // Convert Each Question into JSON Format
        for (int i = 0; i < all.size(); i++) {
            array.append(all[i].toJson());
        }

        QFile file(questionsFile());

        if (file.open(QIODevice::WriteOnly)) {
            file.write(QJsonDocument(array).toJson(QJsonDocument::Indented));
        }
    }

    // Read Examination Settings from the JSON File
    void loadExamSettings() {
        QFile file(examFile());

        if (!file.open(QIODevice::ReadOnly)) {
            return;
        }

        QJsonObject object = QJsonDocument::fromJson(file.readAll()).object();

        QString title = object["title"].toString("General Knowledge Examination");
        int duration = object["duration"].toInt(10);

        exam.setDetails(title, duration);
    }

    // Save Examination Settings into the JSON File
    void saveExamSettings() {
        QJsonObject object;

        object["title"] = exam.getTitle();
        object["duration"] = exam.getDuration();

        QFile file(examFile());

        if (file.open(QIODevice::WriteOnly)) {
            file.write(QJsonDocument(object).toJson(QJsonDocument::Indented));
        }
    }

    // Read Previous Examination Results from the JSON File
    void loadResults() {
        QFile file(resultsFile());

        if (!file.open(QIODevice::ReadOnly)) {
            return;
        }

        QJsonArray array = QJsonDocument::fromJson(file.readAll()).array();

        // Convert Each JSON Object into a Result Object
        for (int i = 0; i < array.size(); i++) {
            resultHistory.append(Result::fromJson(array[i].toObject()));
        }
    }

    // Save Examination Results into the JSON File
    void saveResults() {
        QJsonArray array;

        // Convert Each Result into JSON Format
        for (int i = 0; i < resultHistory.size(); i++) {
            array.append(resultHistory[i].toJson());
        }

        QFile file(resultsFile());

        if (file.open(QIODevice::WriteOnly)) {
            file.write(QJsonDocument(array).toJson(QJsonDocument::Indented));
        }
    }
};

// Main Function: Start Qt and Load the Main QML Screen
int main(int argc, char *argv[]) {
    QGuiApplication application(argc, argv);

    // Set Application Information
    QGuiApplication::setApplicationName("MCQ Master");
    QGuiApplication::setOrganizationName("MCQ Master Project");

    // Create the Application Controller
    AppController controller;

    // Create the QML Engine and Connect the C++ Controller
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("app", &controller);

    // Exit the Application if the Main QML Screen Cannot Be Created
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &application,
        []() {
            QCoreApplication::exit(-1);
        },
        Qt::QueuedConnection
    );

    // Load the Main QML Module
    engine.loadFromModule("MCQMaster", "Main");

    return application.exec();
}

#include "main.moc"
