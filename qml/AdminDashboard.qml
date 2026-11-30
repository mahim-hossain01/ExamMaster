import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Administrator Dashboard
Page {
    // Navigation Signals for Admin Pages
    signal questionsRequested()
    signal examRequested()
    signal resultsRequested()
    signal logoutRequested()
    background: Rectangle { color: "#0B1020" }

    // Main Dashboard Layout
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 28
        spacing: 20
        RowLayout {
            Layout.fillWidth: true
            Label { text: "MCQ Master"; color: "white"; font.pixelSize: 27; font.bold: true }
            Item { Layout.fillWidth: true }
            Label { text: "Administrator"; color: "#AAB5D2" }
            Button { text: "Logout"; onClicked: logoutRequested() }
        }
        Label { text: "Admin Dashboard"; color: "white"; font.pixelSize: 24; font.bold: true }
        // Display Question, Examination and Result Summary Cards
        // Dashboard Summary Cards
        GridLayout {
            Layout.fillWidth: true
            columns: width > 700 ? 3 : 1
            columnSpacing: 14
            Repeater {
                model: [
                    {title:"Question Bank", value:app.questionCount.toString(), note:"Stored questions"},
                    {title:"Examination", value:app.examTitle, note:app.examDuration+" minute duration"},
                    {title:"Results", value:app.results.length.toString(), note:"Recorded attempts"}
                ]
                delegate: Rectangle {
                    required property var modelData
                    Layout.fillWidth: true
                    Layout.preferredHeight: 120
                    radius: 15
                    color: "#182442"
                    border.color: "#34456F"
                    Column {
                        anchors.fill: parent
                        anchors.margins: 16
                        spacing: 7
                        Label { text: modelData.title; color: "#AAB5D2" }
                        Label { text: modelData.value; color: "white"; font.pixelSize: 20; font.bold: true; width: parent.width; elide: Text.ElideRight }
                        Label { text: modelData.note; color: "#8290B4"; font.pixelSize: 12 }
                    }
                }
            }
        }
        Label { text: "Manage your examination system"; color: "white"; font.pixelSize: 19; font.bold: true }
        GridLayout {
            Layout.fillWidth: true
            columns: width > 700 ? 2 : 1
            columnSpacing: 14
            rowSpacing: 14
            Button { Layout.fillWidth: true; Layout.preferredHeight: 70; text: "Question Management"; onClicked: questionsRequested() }
            Button { Layout.fillWidth: true; Layout.preferredHeight: 70; text: "Examination Management"; onClicked: examRequested() }
            Button { Layout.fillWidth: true; Layout.preferredHeight: 70; text: "View Results"; onClicked: resultsRequested() }
        }
        Item { Layout.fillHeight: true }
        Label { text: "MCQ Master | Academic Mini Project"; color: "#657394"; Layout.alignment: Qt.AlignHCenter }
    }
}
