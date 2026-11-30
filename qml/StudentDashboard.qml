import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Student Dashboard
Page {
    // Navigation Signals for Student Actions
    signal startExamRequested()
    signal resultsRequested()
    signal logoutRequested()
    background: Rectangle { color: "#0B1020" }

    // Display Examination Information and Student Actions
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 30
        spacing: 22
        RowLayout {
            Layout.fillWidth: true
            Label { text: "MCQ Master"; color: "white"; font.pixelSize: 27; font.bold: true }
            Item { Layout.fillWidth: true }
            Label { text: app.userName; color: "#AAB5D2" }
            Button { text: "Logout"; onClicked: logoutRequested() }
        }
        Label { text: "Student Dashboard"; color: "white"; font.pixelSize: 25; font.bold: true }
        // Examination Information Card
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 230
            radius: 18
            color: "#182442"
            border.color: "#34456F"
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 24
                spacing: 12
                Label { text: "Available Examination"; color: "#AAB5D2" }
                Label { text: app.examTitle; color: "white"; font.pixelSize: 25; font.bold: true; wrapMode: Text.WordWrap }
                Label { text: app.questionCount + " questions  •  " + app.examDuration + " minutes"; color: "#AAB5D2" }
                Button { text: "Start Examination"; enabled: app.questionCount > 0; onClicked: startExamRequested() }
            }
        }
        Button { text: "View Previous Results"; onClicked: resultsRequested() }
        Item { Layout.fillHeight: true }
        Label { text: "Read each question carefully. The timer starts when you begin."; color: "#657394"; Layout.alignment: Qt.AlignHCenter }
    }
}
