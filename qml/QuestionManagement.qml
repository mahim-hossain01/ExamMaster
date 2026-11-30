import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Question Management Screen for Adding, Editing and Deleting Questions
Page {
    signal backRequested()
    // Store the ID of the Question Currently Being Edited
    property int editingId: -1
    background: Rectangle { color: "#0B1020" }

    // Arrange the Question Form and Question Bank
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 10
        RowLayout {
            Layout.fillWidth: true
            Button { text: "Back"; onClicked: backRequested() }
            Label { text: "Question Management"; color: "white"; font.pixelSize: 23; font.bold: true }
            Item { Layout.fillWidth: true }
            Label { text: app.questionCount + " questions"; color: "#AAB5D2" }
        }
        // Question Input Form
        ScrollView {
            Layout.fillWidth: true
            Layout.preferredHeight: 330
            clip: true
            ColumnLayout {
                width: parent.width
                spacing: 7
                TextField { id: questionText; Layout.fillWidth: true; placeholderText: "Enter question text" }
                TextField { id: optionA; Layout.fillWidth: true; placeholderText: "Option A" }
                TextField { id: optionB; Layout.fillWidth: true; placeholderText: "Option B" }
                TextField { id: optionC; Layout.fillWidth: true; placeholderText: "Option C" }
                TextField { id: optionD; Layout.fillWidth: true; placeholderText: "Option D" }
                RowLayout {
                    Label { text: "Correct option"; color: "#AAB5D2" }
                    ComboBox { id: correctOption; model: ["A","B","C","D"] }
                    Label { text: "Marks"; color: "#AAB5D2" }
                    SpinBox { id: marks; from: 1; to: 20; value: 1 }
                }
                RowLayout {
                    Button { text: editingId === -1 ? "Add Question" : "Save Changes"; onClicked: saveQuestion() }
                    Button { text: "Clear"; onClicked: clearForm() }
                    Label { id: statusLabel; color: "#8FD6B0"; wrapMode: Text.WordWrap }
                }
            }
        }
        Label { text: "Question Bank"; color: "white"; font.pixelSize: 19; font.bold: true }
        // Display All Questions Stored in the Question Bank
        ListView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            spacing: 7
            model: app.questions
            delegate: Rectangle {
                required property var modelData
                width: ListView.view.width
                height: 78
                radius: 10
                color: "#182442"
                border.color: "#34456F"
                RowLayout {
                    anchors.fill: parent
                    anchors.margins: 10
                    Label { Layout.fillWidth: true; text: modelData.id + ". " + modelData.text; color: "white"; wrapMode: Text.WordWrap; elide: Text.ElideRight }
                    Button { text: "Edit"; onClicked: loadQuestion(modelData) }
                    Button { text: "Delete"; onClicked: app.deleteQuestion(modelData.id) }
                }
            }
        }
    }
    // Validate the Form and Save a New or Updated Question
    function saveQuestion() {
        var options = [optionA.text, optionB.text, optionC.text, optionD.text]
        var ok = editingId === -1
            ? app.addQuestion(questionText.text, options, correctOption.currentIndex, marks.value)
            : app.updateQuestion(editingId, questionText.text, options, correctOption.currentIndex, marks.value)
        if (ok) { statusLabel.text = "Question saved."; clearForm() }
        else statusLabel.text = "Complete the question and all four options."
    }
    // Load Selected Question Details into the Form for Editing
    function loadQuestion(q) {
        editingId = q.id; questionText.text = q.text
        optionA.text = q.options[0]; optionB.text = q.options[1]
        optionC.text = q.options[2]; optionD.text = q.options[3]
        correctOption.currentIndex = q.correctIndex; marks.value = q.marks
        statusLabel.text = "Editing question " + q.id
    }
    // Clear the Form and Return to New Question Mode
    function clearForm() {
        editingId = -1; questionText.text = ""; optionA.text = ""
        optionB.text = ""; optionC.text = ""; optionD.text = ""
        correctOption.currentIndex = 0; marks.value = 1
    }
}
