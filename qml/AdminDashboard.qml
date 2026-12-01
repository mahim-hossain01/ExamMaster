import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import MCQMaster
import "components"

// Administrator Dashboard (Displayed Inside Main Content Panel)
Page {
    id: root
    signal questionsRequested()
    signal examRequested()
    signal resultsRequested()
    signal logoutRequested()

    background: Rectangle { color: "transparent" }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: Theme.spaceXL
        spacing: Theme.spaceLG

        // Page Header
        ColumnLayout {
            Layout.fillWidth: true
            spacing: Theme.spaceXS

            Text {
                text: "Dashboard"
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontTitle
                font.weight: Font.Bold
                color: Theme.textPrimary
            }

            Text {
                text: "Overview of your question bank, active examination, and student results."
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontMD
                color: Theme.textSecondary
                wrapMode: Text.WordWrap
                Layout.fillWidth: true
            }
        }

        // Real Statistics Cards
        GridLayout {
            Layout.fillWidth: true
            columns: width > 680 ? 3 : 1
            columnSpacing: Theme.spaceMD
            rowSpacing: Theme.spaceMD

            StatCard {
                title: "Total Questions"
                value: app.questionCount.toString()
                subtitle: "Stored in question bank"
                iconName: "questions"
            }

            StatCard {
                title: "Exam Duration"
                value: app.examDuration + " min"
                subtitle: app.examTitle
                iconName: "clock"
            }

            StatCard {
                title: "Total Results"
                value: app.results.length.toString()
                subtitle: "Recorded exam attempts"
                iconName: "results"
            }
        }

        // Quick Actions Section
        ColumnLayout {
            Layout.fillWidth: true
            spacing: Theme.spaceMD

            Text {
                text: "Quick Actions"
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontLG
                font.weight: Font.DemiBold
                color: Theme.textPrimary
            }

            GridLayout {
                Layout.fillWidth: true
                columns: width > 680 ? 3 : 1
                columnSpacing: Theme.spaceMD
                rowSpacing: Theme.spaceMD

                // Quick Action Card 1
                Rectangle {
                    Layout.fillWidth: true
                    implicitHeight: 96
                    radius: Theme.radiusLG
                    color: qa1Mouse.containsMouse ? Theme.bgSelected : Theme.bgCard
                    border.width: 1
                    border.color: Theme.borderSubtle

                    Behavior on color { ColorAnimation { duration: Theme.transitionMs } }

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: Theme.spaceMD
                        spacing: Theme.spaceXS
                        Text {
                            text: "Manage Questions"
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.fontMD
                            font.weight: Font.DemiBold
                            color: Theme.textPrimary
                        }
                        Text {
                            text: "Add, edit, or remove MCQ items"
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.fontXS
                            color: Theme.textSecondary
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }
                    }

                    MouseArea {
                        id: qa1Mouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: root.questionsRequested()
                    }
                }

                // Quick Action Card 2
                Rectangle {
                    Layout.fillWidth: true
                    implicitHeight: 96
                    radius: Theme.radiusLG
                    color: qa2Mouse.containsMouse ? Theme.bgSelected : Theme.bgCard
                    border.width: 1
                    border.color: Theme.borderSubtle

                    Behavior on color { ColorAnimation { duration: Theme.transitionMs } }

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: Theme.spaceMD
                        spacing: Theme.spaceXS
                        Text {
                            text: "Exam Settings"
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.fontMD
                            font.weight: Font.DemiBold
                            color: Theme.textPrimary
                        }
                        Text {
                            text: "Configure title and time limit"
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.fontXS
                            color: Theme.textSecondary
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }
                    }

                    MouseArea {
                        id: qa2Mouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: root.examRequested()
                    }
                }

                // Quick Action Card 3
                Rectangle {
                    Layout.fillWidth: true
                    implicitHeight: 96
                    radius: Theme.radiusLG
                    color: qa3Mouse.containsMouse ? Theme.bgSelected : Theme.bgCard
                    border.width: 1
                    border.color: Theme.borderSubtle

                    Behavior on color { ColorAnimation { duration: Theme.transitionMs } }

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: Theme.spaceMD
                        spacing: Theme.spaceXS
                        Text {
                            text: "View Results"
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.fontMD
                            font.weight: Font.DemiBold
                            color: Theme.textPrimary
                        }
                        Text {
                            text: "Review student scores and history"
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.fontXS
                            color: Theme.textSecondary
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }
                    }

                    MouseArea {
                        id: qa3Mouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: root.resultsRequested()
                    }
                }
            }
        }

        Item { Layout.fillHeight: true }
    }
}
