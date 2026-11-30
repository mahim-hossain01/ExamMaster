import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Examination Management Screen
Page {
    signal backRequested()
    background: Rectangle { color: "#0B1020" }
    // Allow the Administrator to Set the Examination Details
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 28
        spacing: 18
        RowLayout {
            Button { text: "Back"; onClicked: backRequested() }
            Label { text: "Examination Management"; color: "white"; font.pixelSize: 23; font.bold: true }
        }
        // Examination Settings Form
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 280
            radius: 16
            color: "#182442"
            border.color: "#34456F"
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 22
                spacing: 13
                Label { text: "Examination Settings"; color: "white"; font.pixelSize: 20; font.bold: true }
                TextField { id: titleField; Layout.fillWidth: true; placeholderText: "Examination title"; text: app.examTitle }
                RowLayout {
                    Label { text: "Duration (minutes)"; color: "#AAB5D2" }
                    SpinBox { id: durationField; from: 1; to: 180; value: app.examDuration }
                }
                Label {
                    text: app.questionCount + " questions will be included. Question order is shuffled when the student starts."
                    color: "#AAB5D2"; wrapMode: Text.WordWrap; Layout.fillWidth: true
                }
                Button {
                    text: "Save Examination Settings"
                    onClicked: { app.configureExam(titleField.text, durationField.value); statusLabel.text = "Settings saved." }
                }
                Label { id: statusLabel; color: "#8FD6B0" }
            }
        }
        Item { Layout.fillHeight: true }
    }
}
