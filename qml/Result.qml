import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import MCQMaster
import "components"

// Results Screen (Shared Between Admin Results Table and Student Result Summary)
Page {
    id: root
    property bool isAdminView: false
    signal backRequested()

    background: Rectangle { color: isAdminView ? "transparent" : Theme.bgWindow }

    // Helper to Compute Percentage Safely
    function calcPercentage(score, totalMarks) {
        if (!totalMarks || totalMarks <= 0) return 0
        return Math.round((score / totalMarks) * 100)
    }

    // Outer Container: Transparent When Embedded in Admin Shell, Inset Panel for Student
    Rectangle {
        anchors.fill: parent
        anchors.margins: root.isAdminView ? 0 : Theme.spaceMD
        radius: root.isAdminView ? 0 : Theme.radiusPanel
        color: root.isAdminView ? "transparent" : Theme.bgPanel

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: Theme.spaceXL
            spacing: Theme.spaceLG

            // Header Row
            RowLayout {
                Layout.fillWidth: true
                spacing: Theme.spaceMD

                Text {
                    text: root.isAdminView ? "Results" : "Examination Result"
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontTitle
                    font.weight: Font.Bold
                    color: Theme.textPrimary
                }

                Item { Layout.fillWidth: true }

                AppButton {
                    visible: !root.isAdminView
                    text: "Return to Dashboard"
                    variant: "secondary"
                    onClicked: root.backRequested()
                }
            }

            // Student Latest Result Summary Card (Hidden in Admin Table View)
            Rectangle {
                id: summaryCard
                visible: !root.isAdminView
                Layout.fillWidth: true
                implicitHeight: summaryCol.implicitHeight + Theme.spaceLG * 2
                radius: Theme.radiusLG
                color: Theme.bgCard
                border.width: 1
                border.color: Theme.borderSubtle

                readonly property bool hasLast: app.lastResult.score !== undefined
                readonly property int pct: hasLast ? root.calcPercentage(app.lastResult.score, app.lastResult.totalMarks) : 0
                readonly property bool passed: pct >= 50

                ColumnLayout {
                    id: summaryCol
                    anchors.fill: parent
                    anchors.margins: Theme.spaceLG
                    spacing: Theme.spaceMD

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: Theme.spaceMD

                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: 4

                            Text {
                                text: summaryCard.hasLast
                                      ? (app.lastResult.examTitle || "Latest Attempt")
                                      : "No Result Yet"
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.fontLG
                                font.weight: Font.Bold
                                color: Theme.textPrimary
                            }

                            Text {
                                text: summaryCard.hasLast
                                      ? (app.lastResult.studentName + "  •  " + (app.lastResult.dateTime || ""))
                                      : "Complete an examination to generate your result."
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.fontSM
                                color: Theme.textSecondary
                            }
                        }

                        // Pass / Fail Badge
                        Rectangle {
                            visible: summaryCard.hasLast
                            implicitWidth: statusLbl.implicitWidth + Theme.spaceLG
                            implicitHeight: 32
                            radius: Theme.radiusPill
                            color: summaryCard.passed ? Theme.successSoft : Theme.dangerSoft

                            Text {
                                id: statusLbl
                                anchors.centerIn: parent
                                text: summaryCard.passed ? "PASS" : "FAIL"
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.fontXS
                                font.weight: Font.Bold
                                color: summaryCard.passed ? Theme.success : Theme.danger
                            }
                        }
                    }

                    // Metrics Row (Marks, Total, Percentage)
                    GridLayout {
                        visible: summaryCard.hasLast
                        Layout.fillWidth: true
                        columns: 3
                        columnSpacing: Theme.spaceMD

                        Rectangle {
                            Layout.fillWidth: true
                            implicitHeight: 74
                            radius: Theme.radiusMD
                            color: Theme.bgInput
                            border.width: 1
                            border.color: Theme.borderSubtle
                            ColumnLayout {
                                anchors.centerIn: parent
                                spacing: 2
                                Text {
                                    Layout.alignment: Qt.AlignHCenter
                                    text: "MARKS"
                                    font.family: Theme.fontFamily
                                    font.pixelSize: Theme.fontXS
                                    color: Theme.textSecondary
                                }
                                Text {
                                    Layout.alignment: Qt.AlignHCenter
                                    text: (app.lastResult.score || 0) + " / " + (app.lastResult.totalMarks || 0)
                                    font.family: Theme.fontFamily
                                    font.pixelSize: Theme.fontLG
                                    font.weight: Font.Bold
                                    color: Theme.textPrimary
                                }
                            }
                        }

                        Rectangle {
                            Layout.fillWidth: true
                            implicitHeight: 74
                            radius: Theme.radiusMD
                            color: Theme.bgInput
                            border.width: 1
                            border.color: Theme.borderSubtle
                            ColumnLayout {
                                anchors.centerIn: parent
                                spacing: 2
                                Text {
                                    Layout.alignment: Qt.AlignHCenter
                                    text: "CORRECT ANSWERS"
                                    font.family: Theme.fontFamily
                                    font.pixelSize: Theme.fontXS
                                    color: Theme.textSecondary
                                }
                                Text {
                                    Layout.alignment: Qt.AlignHCenter
                                    text: (app.lastResult.correctCount || 0) + " / " + (app.lastResult.totalQuestions || 0)
                                    font.family: Theme.fontFamily
                                    font.pixelSize: Theme.fontLG
                                    font.weight: Font.Bold
                                    color: Theme.textPrimary
                                }
                            }
                        }

                        Rectangle {
                            Layout.fillWidth: true
                            implicitHeight: 74
                            radius: Theme.radiusMD
                            color: Theme.bgInput
                            border.width: 1
                            border.color: Theme.borderSubtle
                            ColumnLayout {
                                anchors.centerIn: parent
                                spacing: 2
                                Text {
                                    Layout.alignment: Qt.AlignHCenter
                                    text: "PERCENTAGE"
                                    font.family: Theme.fontFamily
                                    font.pixelSize: Theme.fontXS
                                    color: Theme.textSecondary
                                }
                                Text {
                                    Layout.alignment: Qt.AlignHCenter
                                    text: summaryCard.pct + "%"
                                    font.family: Theme.fontFamily
                                    font.pixelSize: Theme.fontLG
                                    font.weight: Font.Bold
                                    color: summaryCard.passed ? Theme.success : Theme.danger
                                }
                            }
                        }
                    }
                }
            }

            // Results Table Header
            Rectangle {
                Layout.fillWidth: true
                height: 40
                color: "transparent"

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: Theme.spaceMD
                    anchors.rightMargin: Theme.spaceMD
                    spacing: Theme.spaceMD

                    Text {
                        Layout.fillWidth: true
                        Layout.preferredWidth: 160
                        text: "STUDENT"
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontXS
                        font.weight: Font.DemiBold
                        color: Theme.textSecondary
                    }

                    Text {
                        Layout.fillWidth: true
                        Layout.preferredWidth: 200
                        text: "EXAM"
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontXS
                        font.weight: Font.DemiBold
                        color: Theme.textSecondary
                    }

                    Text {
                        Layout.preferredWidth: 100
                        text: "MARKS"
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontXS
                        font.weight: Font.DemiBold
                        color: Theme.textSecondary
                    }

                    Text {
                        Layout.preferredWidth: 100
                        text: "PERCENTAGE"
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontXS
                        font.weight: Font.DemiBold
                        color: Theme.textSecondary
                    }

                    Text {
                        Layout.preferredWidth: 90
                        text: "STATUS"
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontXS
                        font.weight: Font.DemiBold
                        color: Theme.textSecondary
                    }
                }

                Rectangle {
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.bottom: parent.bottom
                    height: 1
                    color: Theme.borderSubtle
                }
            }

            // Empty State
            Item {
                Layout.fillWidth: true
                Layout.fillHeight: true
                visible: app.results.length === 0

                Text {
                    anchors.centerIn: parent
                    text: "No examination results recorded yet."
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontMD
                    color: Theme.textSecondary
                }
            }

            // Results Table Rows
            ListView {
                Layout.fillWidth: true
                Layout.fillHeight: true
                visible: app.results.length > 0
                clip: true
                model: app.results

                delegate: Rectangle {
                    required property var modelData
                    readonly property int pct: root.calcPercentage(modelData.score, modelData.totalMarks)
                    readonly property bool passed: pct >= 50

                    width: ListView.view.width
                    height: Theme.rowHeight
                    color: rowMouse.containsMouse ? Theme.bgHover : "transparent"

                    Behavior on color { ColorAnimation { duration: Theme.transitionMs } }

                    MouseArea {
                        id: rowMouse
                        anchors.fill: parent
                        hoverEnabled: true
                    }

                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: Theme.spaceMD
                        anchors.rightMargin: Theme.spaceMD
                        spacing: Theme.spaceMD

                        ColumnLayout {
                            Layout.fillWidth: true
                            Layout.preferredWidth: 160
                            spacing: 2
                            Text {
                                Layout.fillWidth: true
                                text: modelData.studentName || "Student"
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.fontMD
                                font.weight: Font.Medium
                                color: Theme.textPrimary
                                elide: Text.ElideRight
                            }
                            Text {
                                Layout.fillWidth: true
                                text: modelData.dateTime || ""
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.fontXS
                                color: Theme.textSecondary
                                elide: Text.ElideRight
                            }
                        }

                        Text {
                            Layout.fillWidth: true
                            Layout.preferredWidth: 200
                            text: modelData.examTitle || ""
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.fontSM
                            color: Theme.textSecondary
                            elide: Text.ElideRight
                        }

                        Text {
                            Layout.preferredWidth: 100
                            text: modelData.score + " / " + modelData.totalMarks
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.fontMD
                            font.weight: Font.Medium
                            color: Theme.textPrimary
                        }

                        Text {
                            Layout.preferredWidth: 100
                            text: pct + "%"
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.fontMD
                            font.weight: Font.DemiBold
                            color: Theme.textPrimary
                        }

                        Rectangle {
                            Layout.preferredWidth: 90
                            Layout.preferredHeight: 28
                            radius: Theme.radiusPill
                            color: passed ? Theme.successSoft : Theme.dangerSoft

                            Text {
                                anchors.centerIn: parent
                                text: passed ? "Pass" : "Fail"
                                font.family: Theme.fontFamily
                                font.pixelSize: Theme.fontXS
                                font.weight: Font.DemiBold
                                color: passed ? Theme.success : Theme.danger
                            }
                        }
                    }

                    Rectangle {
                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.bottom: parent.bottom
                        height: 1
                        color: Theme.borderSubtle
                    }
                }
            }
        }
    }
}
