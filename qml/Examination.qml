import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import MCQMaster
import "components"

// Examination Screen During a Student Attempt
Page {
    id: root
    signal finishRequested()

    property int remainingSeconds: app.examDuration * 60

    background: Rectangle { color: Theme.bgWindow }

    // Countdown Timer: Automatically Submit When Time Reaches Zero
    Timer {
        interval: 1000
        repeat: true
        running: app.examActive
        onTriggered: {
            if (root.remainingSeconds > 0) {
                root.remainingSeconds--
            } else {
                app.submitExam()
                root.finishRequested()
            }
        }
    }

    // Inset Main Content Panel (#1F1F1F, 20px Rounded Corners)
    Rectangle {
        anchors.fill: parent
        anchors.margins: Theme.spaceMD
        radius: Theme.radiusPanel
        color: Theme.bgPanel

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: Theme.spaceXL
            spacing: Theme.spaceMD

            // Header: Exam Title, Question Counter & Countdown Timer
            RowLayout {
                Layout.fillWidth: true
                spacing: Theme.spaceMD

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 2

                    Text {
                        Layout.fillWidth: true
                        text: app.examTitle
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontXL
                        font.weight: Font.Bold
                        color: Theme.textPrimary
                        elide: Text.ElideRight
                    }

                    Text {
                        text: "Question " + (app.currentQuestionIndex + 1) + " of " + app.examQuestionCount
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontSM
                        color: Theme.textSecondary
                    }
                }

                // Countdown Timer Badge
                Rectangle {
                    implicitWidth: timerRow.implicitWidth + Theme.spaceMD * 2
                    implicitHeight: 38
                    radius: Theme.radiusPill
                    color: root.remainingSeconds < 60 ? Theme.dangerSoft : Theme.bgCard
                    border.width: 1
                    border.color: root.remainingSeconds < 60 ? Theme.danger : Theme.borderSubtle

                    RowLayout {
                        id: timerRow
                        anchors.centerIn: parent
                        spacing: Theme.spaceSM

                        LineIcon {
                            name: "clock"
                            size: 16
                            iconColor: root.remainingSeconds < 60 ? Theme.danger : Theme.textSecondary
                        }

                        Text {
                            text: {
                                var mins = Math.floor(root.remainingSeconds / 60).toString().padStart(2, "0")
                                var secs = (root.remainingSeconds % 60).toString().padStart(2, "0")
                                return mins + ":" + secs
                            }
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.fontMD
                            font.weight: Font.Bold
                            color: root.remainingSeconds < 60 ? Theme.danger : Theme.textPrimary
                        }
                    }
                }
            }

            // Progress Bar
            Rectangle {
                Layout.fillWidth: true
                height: 6
                radius: Theme.radiusPill
                color: Theme.bgSelected

                Rectangle {
                    width: app.examQuestionCount > 0
                           ? parent.width * ((app.currentQuestionIndex + 1) / app.examQuestionCount)
                           : 0
                    height: parent.height
                    radius: Theme.radiusPill
                    color: Theme.accent

                    Behavior on width {
                        NumberAnimation { duration: Theme.transitionMs }
                    }
                }
            }

            // Main Split Area: Question + Options (Left) and Question Navigator (Right)
            RowLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: Theme.spaceLG

                // Question & Options Card
                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    radius: Theme.radiusLG
                    color: Theme.bgCard
                    border.width: 1
                    border.color: Theme.borderSubtle

                    // Cooldown Timer Prevents Trackpad Inertia from Skipping Multiple Questions
                    Timer {
                        id: scrollCooldown
                        interval: 180
                        repeat: false
                    }

                    // Scroll Up for Previous Question, Scroll Down for Next Question
                    WheelHandler {
                        acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad
                        onWheel: function(event) {
                            if (scrollCooldown.running) return
                            if (event.angleDelta.y < 0) {
                                app.nextQuestion()
                                scrollCooldown.start()
                            } else if (event.angleDelta.y > 0) {
                                app.previousQuestion()
                                scrollCooldown.start()
                            }
                        }
                    }

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: Theme.spaceLG
                        spacing: Theme.spaceMD

                        Text {
                            Layout.fillWidth: true
                            text: app.currentQuestion.text || "No question available"
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.fontLG
                            font.weight: Font.DemiBold
                            color: Theme.textPrimary
                            wrapMode: Text.WordWrap
                        }

                        // Four Selectable Option Cards
                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: Theme.spaceSM + 2

                            Repeater {
                                model: app.currentQuestion.options || []

                                delegate: Rectangle {
                                    required property var modelData
                                    required property int index

                                    readonly property bool isSelected: app.currentAnswer === index
                                    readonly property var letters: ["A", "B", "C", "D"]

                                    Layout.fillWidth: true
                                    implicitHeight: Math.max(54, optText.implicitHeight + Theme.spaceMD * 2)
                                    radius: Theme.radiusMD
                                    color: isSelected
                                           ? Theme.accentSoft
                                           : (optMouse.containsMouse ? Theme.bgSelected : Theme.bgInput)
                                    border.width: 1
                                    border.color: isSelected ? Theme.accent : Theme.borderSubtle

                                    Behavior on color { ColorAnimation { duration: Theme.transitionMs } }
                                    Behavior on border.color { ColorAnimation { duration: Theme.transitionMs } }

                                    RowLayout {
                                        anchors.fill: parent
                                        anchors.leftMargin: Theme.spaceMD
                                        anchors.rightMargin: Theme.spaceMD
                                        spacing: Theme.spaceMD

                                        // Option Letter Badge
                                        Rectangle {
                                            Layout.preferredWidth: 28
                                            Layout.preferredHeight: 28
                                            radius: Theme.radiusSM
                                            color: isSelected ? Theme.accent : Theme.bgSelected

                                            Text {
                                                anchors.centerIn: parent
                                                text: letters[index] || ""
                                                font.family: Theme.fontFamily
                                                font.pixelSize: Theme.fontSM
                                                font.weight: Font.Bold
                                                color: isSelected ? Theme.textOnAccent : Theme.textSecondary
                                            }
                                        }

                                        Text {
                                            id: optText
                                            Layout.fillWidth: true
                                            text: modelData
                                            font.family: Theme.fontFamily
                                            font.pixelSize: Theme.fontMD
                                            font.weight: isSelected ? Font.Medium : Font.Normal
                                            color: isSelected ? Theme.textPrimary : Theme.textPrimary
                                            wrapMode: Text.WordWrap
                                        }
                                    }

                                    MouseArea {
                                        id: optMouse
                                        anchors.fill: parent
                                        hoverEnabled: true
                                        cursorShape: Qt.PointingHandCursor
                                        onClicked: app.selectAnswer(index)
                                    }
                                }
                            }
                        }

                        Item { Layout.fillHeight: true }

                        // Navigation & Submit Controls
                        RowLayout {
                            Layout.fillWidth: true
                            spacing: Theme.spaceSM

                            AppButton {
                                text: "Previous"
                                variant: "secondary"
                                enabledState: app.currentQuestionIndex > 0
                                onClicked: app.previousQuestion()
                            }

                            AppButton {
                                text: "Next"
                                variant: "secondary"
                                enabledState: app.currentQuestionIndex < app.examQuestionCount - 1
                                onClicked: app.nextQuestion()
                            }

                            AppButton {
                                text: "Undo"
                                variant: "ghost"
                                onClicked: app.undoAnswerChange()
                            }

                            Item { Layout.fillWidth: true }

                            AppButton {
                                text: "Submit Examination"
                                variant: "primary"
                                onClicked: confirmSubmitDialog.open()
                            }
                        }
                    }
                }

                // Question Number Navigator Panel
                Rectangle {
                    Layout.preferredWidth: 220
                    Layout.fillHeight: true
                    radius: Theme.radiusLG
                    color: Theme.bgCard
                    border.width: 1
                    border.color: Theme.borderSubtle

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: Theme.spaceMD
                        spacing: Theme.spaceMD

                        Text {
                            text: "Questions"
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.fontMD
                            font.weight: Font.DemiBold
                            color: Theme.textPrimary
                        }

                        ScrollView {
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            clip: true

                            Flow {
                                width: parent.width
                                spacing: Theme.spaceSM

                                Repeater {
                                    model: app.examQuestionCount

                                    delegate: Rectangle {
                                        required property int index
                                        readonly property bool isCurrent: app.currentQuestionIndex === index
                                        readonly property bool isAnswered: (app.answersList[index] !== undefined && app.answersList[index] !== -1)

                                        width: 38
                                        height: 38
                                        radius: Theme.radiusSM
                                        color: isCurrent
                                               ? Theme.accent
                                               : (isAnswered ? Theme.accentSoft : Theme.bgSelected)
                                        border.width: 1
                                        border.color: isCurrent || isAnswered ? Theme.accent : Theme.borderSubtle

                                        Behavior on color { ColorAnimation { duration: Theme.transitionMs } }

                                        Text {
                                            anchors.centerIn: parent
                                            text: (index + 1).toString()
                                            font.family: Theme.fontFamily
                                            font.pixelSize: Theme.fontSM
                                            font.weight: Font.DemiBold
                                            color: isCurrent
                                                   ? Theme.textOnAccent
                                                   : (isAnswered ? Theme.accent : Theme.textSecondary)
                                        }

                                        MouseArea {
                                            anchors.fill: parent
                                            cursorShape: Qt.PointingHandCursor
                                            onClicked: app.goToQuestion(index)
                                        }
                                    }
                                }
                            }
                        }

                        // Legend
                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: Theme.spaceXS

                            RowLayout {
                                spacing: Theme.spaceSM
                                Rectangle { width: 10; height: 10; radius: 3; color: Theme.accent }
                                Text { text: "Current"; font.family: Theme.fontFamily; font.pixelSize: Theme.fontXS; color: Theme.textSecondary }
                            }
                            RowLayout {
                                spacing: Theme.spaceSM
                                Rectangle { width: 10; height: 10; radius: 3; color: Theme.accentSoft; border.width: 1; border.color: Theme.accent }
                                Text { text: "Answered"; font.family: Theme.fontFamily; font.pixelSize: Theme.fontXS; color: Theme.textSecondary }
                            }
                            RowLayout {
                                spacing: Theme.spaceSM
                                Rectangle { width: 10; height: 10; radius: 3; color: Theme.bgSelected }
                                Text { text: "Unanswered"; font.family: Theme.fontFamily; font.pixelSize: Theme.fontXS; color: Theme.textSecondary }
                            }
                        }
                    }
                }
            }
        }
    }

    // Submit Confirmation Dialog
    ConfirmDialog {
        id: confirmSubmitDialog
        title: "Submit Examination?"
        message: "Are you sure you want to finish and submit your answers? You cannot change them afterward."
        confirmText: "Submit"
        destructive: false
        onConfirmed: {
            app.submitExam()
            root.finishRequested()
        }
    }
}
