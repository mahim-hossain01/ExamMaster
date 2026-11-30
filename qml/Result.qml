import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Examination Result Screen
Page {
    signal backRequested()
    background: Rectangle { color: "#0B1020" }
    // Display the Latest Result and Previous Result Records
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 26
        spacing: 16
        RowLayout {
            Button { text: "Back"; onClicked: backRequested() }
            Label { text: "Examination Results"; color: "white"; font.pixelSize: 23; font.bold: true }
        }
        // Display the Latest Examination Result
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 145
            radius: 16
            color: "#182442"
            border.color: "#34456F"
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 18
                spacing: 7
                Label {
                    text: app.lastResult.studentName ? "Latest Result – " + app.lastResult.studentName : "No result selected"
                    color: "white"; font.pixelSize: 20; font.bold: true
                }
                Label {
                    text: app.lastResult.score !== undefined
                          ? "Score: " + app.lastResult.score + " / " + app.lastResult.totalMarks
                            + "     Correct: " + app.lastResult.correctCount + " / " + app.lastResult.totalQuestions
                          : "Complete an examination to generate a result."
                    color: "#AAB5D2"; font.pixelSize: 16
                }
                Label { text: app.lastResult.dateTime || ""; color: "#8290B4" }
            }
        }
        Label { text: "Result History"; color: "white"; font.pixelSize: 19; font.bold: true }
        // Display All Previously Saved Results
        ListView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            spacing: 7
            model: app.results
            delegate: Rectangle {
                required property var modelData
                width: ListView.view.width
                height: 78
                radius: 10
                color: "#182442"
                border.color: "#34456F"
                Column {
                    anchors.fill: parent
                    anchors.margins: 11
                    spacing: 4
                    Label { text: modelData.studentName + " | " + modelData.examTitle; color: "white"; font.bold: true }
                    Label {
                        text: "Score: " + modelData.score + "/" + modelData.totalMarks
                              + " • Correct: " + modelData.correctCount + "/" + modelData.totalQuestions
                        color: "#AAB5D2"
                    }
                    Label { text: modelData.dateTime; color: "#8290B4"; font.pixelSize: 11 }
                }
            }
        }
    }
}
