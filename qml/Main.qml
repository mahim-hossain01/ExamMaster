import QtQuick
import QtQuick.Controls

// Main Application Window and Screen Navigation
ApplicationWindow {
    width: 1180
    height: 760
    minimumWidth: 900
    minimumHeight: 620
    visible: true
    title: "MCQ Master"
    color: "#0B1020"

    // StackView Loads and Changes Between Application Screens
    StackView {
        id: stack
        anchors.fill: parent
        initialItem: loginPage
    }

    Component {
        id: loginPage
        Login {
            onLoginSucceeded: {
                if (app.userRole === "admin") stack.replace(adminPage)
                else stack.replace(studentPage)
            }
        }
    }
    Component {
        id: adminPage
        AdminDashboard {
            onQuestionsRequested: stack.push(questionPage)
            onExamRequested: stack.push(examPage)
            onResultsRequested: stack.push(resultPage)
            onLogoutRequested: {
                app.logout()
                stack.clear()
                stack.push(loginPage)
            }
        }
    }
    Component {
        id: studentPage
        StudentDashboard {
            onStartExamRequested: {
                if (app.startExam()) stack.push(examinationPage)
            }
            onResultsRequested: stack.push(resultPage)
            onLogoutRequested: {
                app.logout()
                stack.clear()
                stack.push(loginPage)
            }
        }
    }
    Component {
        id: questionPage
        QuestionManagement { onBackRequested: stack.pop() }
    }
    Component {
        id: examPage
        ExamManagement { onBackRequested: stack.pop() }
    }
    Component {
        id: examinationPage
        Examination { onFinishRequested: stack.replace(resultPage) }
    }
    Component {
        id: resultPage
        Result { onBackRequested: stack.pop() }
    }
}
