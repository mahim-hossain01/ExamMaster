import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import MCQMaster
import "components"

// Student Dashboard Screen
Page {
    id: root
    signal startExamRequested()
    signal resultsRequested()
    signal logoutRequested()

    background: Rectangle { color: Theme.bgWindow }

    // Inset Main Content Panel (#1F1F1F, 20px Rounded Corners)
    Rectangle {
        anchors.fill: parent
        anchors.margins: Theme.spaceMD
        radius: Theme.radiusPanel
        color: Theme.bgPanel

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: Theme.spaceXL
            spacing: Theme.spaceLG

            // Top Header
            RowLayout {
                Layout.fillWidth: true
                spacing: Theme.spaceMD

                Rectangle {
                    width: 40
                    height: 40
                    radius: Theme.radiusSM
                    color: Theme.accentSoft

                    LineIcon {
                        anchors.centerIn: parent
                        name: "logo"
                        size: 20
                        iconColor: Theme.accent
                    }
                }

                ColumnLayout {
                    spacing: 2
                    Text {
                        text: "Welcome, " + (app.userName || "Student")
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontXL
                        font.weight: Font.Bold
                        color: Theme.textPrimary
                    }
                    Text {
                        text: "MCQ Master  •  Student Portal"
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontSM
                        color: Theme.textSecondary
                    }
                }

                Item { Layout.fillWidth: true }

                AppButton {
                    text: "Logout"
                    iconName: "logout"
                    variant: "secondary"
                    onClicked: root.logoutRequested()
                }
            }

            Rectangle {
                Layout.fillWidth: true
                height: 1
                color: Theme.borderSubtle
            }

            // Exam Information Card
            Rectangle {
                Layout.fillWidth: true
                Layout.maximumWidth: 720
                Layout.alignment: Qt.AlignHCenter
                Layout.topMargin: Theme.spaceMD
                implicitHeight: cardContent.implicitHeight + Theme.spaceXL * 2
                radius: Theme.radiusLG
                color: Theme.bgCard
                border.width: 1
                border.color: Theme.borderSubtle

                ColumnLayout {
                    id: cardContent
                    anchors.fill: parent
                    anchors.margins: Theme.spaceXL
                    spacing: Theme.spaceMD

                    PillTab {
                        text: app.questionCount > 0 ? "Ready to Start" : "No Questions Available"
                        active: app.questionCount > 0
                    }

                    Text {
                        Layout.fillWidth: true
                        text: app.examTitle
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontTitle
                        font.weight: Font.Bold
                        color: Theme.textPrimary
                        wrapMode: Text.WordWrap
                    }

                    // Exam Details Row
                    RowLayout {
                        Layout.fillWidth: true
                        spacing: Theme.spaceLG

                        RowLayout {
                            spacing: Theme.spaceSM
                            LineIcon { name: "questions"; size: 16; iconColor: Theme.textSecondary }
                            Text {
                                text: app.questionCount + " Questions"
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.fontMD
                                color: Theme.textSecondary
                            }
                        }

                        RowLayout {
                            spacing: Theme.spaceSM
                            LineIcon { name: "clock"; size: 16; iconColor: Theme.textSecondary }
                            Text {
                                text: app.examDuration + " Minutes"
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.fontMD
                                color: Theme.textSecondary
                            }
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 1
                        color: Theme.borderSubtle
                        Layout.topMargin: Theme.spaceXS
                        Layout.bottomMargin: Theme.spaceXS
                    }

                    Text {
                        Layout.fillWidth: true
                        text: "The countdown timer begins as soon as you start. Question order is shuffled for each attempt."
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontSM
                        color: Theme.textSecondary
                        wrapMode: Text.WordWrap
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        Layout.topMargin: Theme.spaceSM
                        spacing: Theme.spaceMD

                        AppButton {
                            text: "Start Examination"
                            variant: "primary"
                            enabledState: app.questionCount > 0
                            onClicked: root.startExamRequested()
                        }

                        AppButton {
                            text: "View Results"
                            iconName: "results"
                            variant: "secondary"
                            onClicked: root.resultsRequested()
                        }
                    }
                }
            }

            Item { Layout.fillHeight: true }
        }
    }
}
