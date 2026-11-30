import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Login Screen for Administrator and Student
Page {
    // Notify Main.qml When Login is Successful
    signal loginSucceeded()
    background: Rectangle {
        gradient: Gradient {
            GradientStop { position: 0; color: "#101A35" }
            GradientStop { position: 1; color: "#251447" }
        }
    }
    // Arrange Login Controls Vertically
    ColumnLayout {
        anchors.centerIn: parent
        width: Math.min(parent.width - 40, 430)
        spacing: 16
        Label {
            text: "MCQ MASTER"
            color: "#F4F6FF"
            font.pixelSize: 34
            font.bold: true
            Layout.alignment: Qt.AlignHCenter
        }
        Label {
            text: "Examination Management System"
            color: "#AAB5D2"
            Layout.alignment: Qt.AlignHCenter
        }
        Rectangle {
            Layout.fillWidth: true
            radius: 18
            color: "#182442"
            border.color: "#34456F"
            implicitHeight: form.implicitHeight + 44
            ColumnLayout {
                id: form
                anchors.fill: parent
                anchors.margins: 22
                spacing: 13
                Label { text: "Sign in"; color: "white"; font.pixelSize: 22; font.bold: true }
                // Username Input Field
                TextField { id: username; Layout.fillWidth: true; placeholderText: "Username"; text: "admin" }
                // Password Input Field
                TextField {
                    id: password
                    Layout.fillWidth: true
                    placeholderText: "Password"
                    echoMode: TextInput.Password
                    text: "admin123"
                    onAccepted: signIn()
                }
                Label { id: errorLabel; Layout.fillWidth: true; color: "#FF8C9A"; text: "" }
                // Submit Login Details
                Button { Layout.fillWidth: true; text: "Sign in"; onClicked: signIn() }
                Label {
                    text: "Admin: admin / admin123\nStudent: student / student123"
                    color: "#AAB5D2"
                    font.pixelSize: 12
                }
            }
        }
    }
    // Check the Entered Username and Password
    function signIn() {
        if (app.login(username.text.trim(), password.text)) {
            errorLabel.text = ""
            loginSucceeded()
        } else errorLabel.text = "Incorrect username or password."
    }
}
