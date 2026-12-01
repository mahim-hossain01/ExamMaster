import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import MCQMaster
import "components"

// Main Application Window and Role-Based Navigation
ApplicationWindow {
    id: root
    width: 1220
    height: 780
    minimumWidth: 960
    minimumHeight: 640
    visible: true
    title: "MCQ Master"
    color: Theme.bgWindow

    // Current Admin Section: "dashboard" | "questions" | "exam" | "results"
    property string adminSection: "dashboard"

    // Main Flow Stack (Login -> Admin Shell or Student Flow)
    StackView {
        id: mainStack
        anchors.fill: parent
        initialItem: loginPage
    }

    Component {
        id: loginPage
        Login {
            onLoginSucceeded: {
                if (app.userRole === "admin") {
                    root.adminSection = "dashboard"
                    mainStack.replace(adminShellPage)
                } else {
                    mainStack.replace(studentPage)
                }
            }
        }
    }

    // Persistent Admin Shell: #121212 Sidebar + Inset #1F1F1F 20px-Rounded Content Panel
    Component {
        id: adminShellPage
        Page {
            background: Rectangle { color: Theme.bgWindow }

            RowLayout {
                anchors.fill: parent
                spacing: 0

                // Left Sidebar (#121212)
                Rectangle {
                    Layout.preferredWidth: Theme.sidebarWidth
                    Layout.fillHeight: true
                    color: Theme.bgSidebar

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: Theme.spaceMD
                        spacing: Theme.spaceXS

                        // App Brand
                        RowLayout {
                            Layout.fillWidth: true
                            Layout.bottomMargin: Theme.spaceLG
                            Layout.leftMargin: Theme.spaceXS
                            spacing: Theme.spaceSM + 4

                            Rectangle {
                                width: 34
                                height: 34
                                radius: Theme.radiusSM
                                color: Theme.accentSoft

                                LineIcon {
                                    anchors.centerIn: parent
                                    name: "logo"
                                    size: 18
                                    iconColor: Theme.accent
                                }
                            }

                            ColumnLayout {
                                spacing: 0
                                Text {
                                    text: "MCQ Master"
                                    font.family: Theme.fontFamily
                                    font.pixelSize: Theme.fontMD
                                    font.weight: Font.Bold
                                    color: Theme.textPrimary
                                }
                                Text {
                                    text: "Administrator"
                                    font.family: Theme.fontFamily
                                    font.pixelSize: Theme.fontXS
                                    color: Theme.textSecondary
                                }
                            }
                        }

                        // Sidebar Navigation Items
                        SidebarItem {
                            text: "Dashboard"
                            iconName: "dashboard"
                            active: root.adminSection === "dashboard"
                            onClicked: root.adminSection = "dashboard"
                        }

                        SidebarItem {
                            text: "Manage Questions"
                            iconName: "questions"
                            active: root.adminSection === "questions"
                            onClicked: root.adminSection = "questions"
                        }

                        SidebarItem {
                            text: "Exam Settings"
                            iconName: "settings"
                            active: root.adminSection === "exam"
                            onClicked: root.adminSection = "exam"
                        }

                        SidebarItem {
                            text: "Results"
                            iconName: "results"
                            active: root.adminSection === "results"
                            onClicked: root.adminSection = "results"
                        }

                        Item { Layout.fillHeight: true }

                        SidebarItem {
                            text: "Logout"
                            iconName: "logout"
                            danger: true
                            onClicked: {
                                app.logout()
                                mainStack.clear()
                                mainStack.push(loginPage)
                            }
                        }
                    }
                }

                // Inset Main Content Panel (#1F1F1F, 20px Rounded Corners)
                Item {
                    Layout.fillWidth: true
                    Layout.fillHeight: true

                    Rectangle {
                        anchors.fill: parent
                        anchors.topMargin: Theme.spaceMD
                        anchors.bottomMargin: Theme.spaceMD
                        anchors.rightMargin: Theme.spaceMD
                        radius: Theme.radiusPanel
                        color: Theme.bgPanel
                        clip: true

                        Loader {
                            anchors.fill: parent
                            sourceComponent: {
                                if (root.adminSection === "questions") return questionComp
                                if (root.adminSection === "exam") return examComp
                                if (root.adminSection === "results") return adminResultComp
                                return adminDashComp
                            }
                        }
                    }
                }
            }
        }
    }

    Component {
        id: adminDashComp
        AdminDashboard {
            onQuestionsRequested: root.adminSection = "questions"
            onExamRequested: root.adminSection = "exam"
            onResultsRequested: root.adminSection = "results"
        }
    }

    Component {
        id: questionComp
        QuestionManagement {
            onBackRequested: root.adminSection = "dashboard"
        }
    }

    Component {
        id: examComp
        ExamManagement {
            onBackRequested: root.adminSection = "dashboard"
        }
    }

    Component {
        id: adminResultComp
        Result {
            isAdminView: true
            onBackRequested: root.adminSection = "dashboard"
        }
    }

    // Student Flow Screens
    Component {
        id: studentPage
        StudentDashboard {
            onStartExamRequested: {
                if (app.startExam()) {
                    mainStack.push(examinationPage)
                }
            }
            onResultsRequested: mainStack.push(studentResultPage)
            onLogoutRequested: {
                app.logout()
                mainStack.clear()
                mainStack.push(loginPage)
            }
        }
    }

    Component {
        id: examinationPage
        Examination {
            onFinishRequested: mainStack.replace(studentResultPage)
        }
    }

    Component {
        id: studentResultPage
        Result {
            isAdminView: false
            onBackRequested: mainStack.pop()
        }
    }
}
