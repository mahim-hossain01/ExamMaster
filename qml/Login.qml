import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import MCQMaster
import "components"

// Login Screen for Administrator and Student
Page {
    id: root
    signal loginSucceeded()

    background: Rectangle {
        color: Theme.bgWindow
    }

    // Centered Login Card
    Rectangle {
        anchors.centerIn: parent
        width: Math.min(parent.width - Theme.spaceXL, 420)
        implicitHeight: formLayout.implicitHeight + Theme.spaceXL * 2
        radius: Theme.radiusPanel
        color: Theme.bgPanel
        border.width: 1
        border.color: Theme.borderSubtle

        ColumnLayout {
            id: formLayout
            anchors.fill: parent
            anchors.margins: Theme.spaceXL
            spacing: Theme.spaceMD

            // Brand Logo & Welcome Header
            RowLayout {
                Layout.fillWidth: true
                spacing: Theme.spaceSM + 4

                Rectangle {
                    width: 44
                    height: 44
                    radius: Theme.radiusMD
                    color: Theme.accentSoft

                    LineIcon {
                        anchors.centerIn: parent
                        name: "logo"
                        size: 22
                        iconColor: Theme.accent
                    }
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 2

                    Text {
                        text: "MCQ Master"
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontLG
                        font.weight: Font.Bold
                        color: Theme.textPrimary
                    }

                    Text {
                        text: "Examination Management System"
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontXS
                        color: Theme.textSecondary
                    }
                }
            }

            Rectangle {
                Layout.fillWidth: true
                height: 1
                color: Theme.borderSubtle
                Layout.topMargin: Theme.spaceXS
                Layout.bottomMargin: Theme.spaceXS
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 4

                Text {
                    text: "Welcome back"
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontXL
                    font.weight: Font.Bold
                    color: Theme.textPrimary
                }

                Text {
                    text: "Sign in with your administrator or student account."
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontSM
                    color: Theme.textSecondary
                    wrapMode: Text.WordWrap
                    Layout.fillWidth: true
                }
            }

            // Username Field
            AppTextField {
                id: usernameField
                Layout.fillWidth: true
                label: "Username"
                placeholderText: "Enter username"
                text: "admin"
                hasError: errorText.text !== ""
                onAccepted: signIn()
            }

            // Password Field with Show/Hide Toggle
            AppTextField {
                id: passwordField
                Layout.fillWidth: true
                label: "Password"
                placeholderText: "Enter password"
                text: "admin123"
                isPassword: true
                hasError: errorText.text !== ""
                onAccepted: signIn()
            }

            // Inline Error Message
            Text {
                id: errorText
                Layout.fillWidth: true
                visible: text !== ""
                text: ""
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSM
                color: Theme.danger
                wrapMode: Text.WordWrap
            }

            // Submit Button
            AppButton {
                Layout.fillWidth: true
                Layout.topMargin: Theme.spaceXS
                text: "Sign In"
                variant: "primary"
                onClicked: signIn()
            }

            // Demo Credentials Hint
            Rectangle {
                Layout.fillWidth: true
                implicitHeight: hintText.implicitHeight + Theme.spaceMD
                radius: Theme.radiusSM
                color: Theme.bgInput
                border.width: 1
                border.color: Theme.borderSubtle

                Text {
                    id: hintText
                    anchors.fill: parent
                    anchors.margins: Theme.spaceSM
                    text: "Admin: admin / admin123   •   Student: student / student123"
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontXS
                    color: Theme.textSecondary
                    horizontalAlignment: Text.AlignHCenter
                    wrapMode: Text.WordWrap
                }
            }
        }
    }

    function signIn() {
        if (app.login(usernameField.text.trim(), passwordField.text)) {
            errorText.text = ""
            loginSucceeded()
        } else {
            errorText.text = "Incorrect username or password."
        }
    }
}
