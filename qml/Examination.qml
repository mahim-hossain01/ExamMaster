import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Examination Screen Displayed During a Student Attempt
Page {
    signal finishRequested()
    // Store the Remaining Examination Time in Seconds
    property int remainingSeconds: app.examDuration * 60
    background: Rectangle { color: "#0B1020" }

    // Countdown Timer: Automatically Submit When Time Reaches Zero
    Timer {
        interval: 1000
        repeat: true
        running: app.examActive
        onTriggered: {
            if (remainingSeconds > 0) remainingSeconds--
            else { app.submitExam(); finishRequested() }
        }
    }

    // Display the Timer, Current Question and Navigation Controls
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 16
        // Examination Title and Remaining Time
        RowLayout {
            Layout.fillWidth: true
            Label { text: app.examTitle; color: "white"; font.pixelSize: 22; font.bold: true; Layout.fillWidth: true }
            Label {
                text: "Time: " + Math.floor(remainingSeconds / 60).toString().padStart(2,"0")
                      + ":" + (remainingSeconds % 60).toString().padStart(2,"0")
                color: remainingSeconds < 60 ? "#FF8C9A" : "#AAB5D2"
                font.pixelSize: 19
                font.bold: true
            }
        }
        Label { text: "Question " + (app.currentQuestionIndex + 1) + " of " + app.examQuestionCount; color: "#AAB5D2" }
        // Question and Answer Area
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 18
            color: "#182442"
            border.color: "#34456F"
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 24
                spacing: 16
                Label {
                    Layout.fillWidth: true
                    text: app.currentQuestion.text || "No question available"
                    color: "white"
                    font.pixelSize: 23
                    font.bold: true
                    wrapMode: Text.WordWrap
                }
                // Create One Radio Button for Each Answer Option
                Repeater {
                    model: app.currentQuestion.options || []
                    delegate: RadioButton {
                        required property var modelData
                        text: modelData
                        checked: app.currentAnswer === index
                        onClicked: app.selectAnswer(index)
                        contentItem: Text {
                            text: parent.text
                            color: "#E8ECF8"
                            verticalAlignment: Text.AlignVCenter
                            leftPadding: 8
                            wrapMode: Text.WordWrap
                        }
                    }
                }
                Item { Layout.fillHeight: true }
                RowLayout {
                    Layout.fillWidth: true
                    Button { text: "Previous"; enabled: app.currentQuestionIndex > 0; onClicked: app.previousQuestion() }
                    Button { text: "Next"; enabled: app.currentQuestionIndex < app.examQuestionCount - 1; onClicked: app.nextQuestion() }
                    Button { text: "Undo Answer Change"; onClicked: app.undoAnswerChange() }
                    Item { Layout.fillWidth: true }
                    Button { text: "Submit Examination"; onClicked: { app.submitExam(); finishRequested() } }
                }
            }
        }
    }
}
