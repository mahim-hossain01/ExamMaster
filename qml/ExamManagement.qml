import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import MCQMaster
import "components"

// Examination Settings Screen
Page {
    id: root
    signal backRequested()

    background: Rectangle { color: "transparent" }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: Theme.spaceXL
        spacing: Theme.spaceLG

        // Page Header
        ColumnLayout {
            Layout.fillWidth: true
            spacing: Theme.spaceXS

            Text {
                text: "Exam Settings"
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontTitle
                font.weight: Font.Bold
                color: Theme.textPrimary
            }

            Text {
                text: "Configure the examination title and duration for students."
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontMD
                color: Theme.textSecondary
            }
        }

        // Settings Form Card
        Rectangle {
            Layout.fillWidth: true
            Layout.maximumWidth: 640
            implicitHeight: formCol.implicitHeight + Theme.spaceLG * 2
            radius: Theme.radiusLG
            color: Theme.bgCard
            border.width: 1
            border.color: Theme.borderSubtle

            ColumnLayout {
                id: formCol
                anchors.fill: parent
                anchors.margins: Theme.spaceLG
                spacing: Theme.spaceMD

                AppTextField {
                    id: titleField
                    Layout.fillWidth: true
                    label: "Examination Title"
                    placeholderText: "e.g. Data Structures Final Quiz"
                    text: app.examTitle
                    hasError: statusMessage.isError
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: Theme.spaceXS + 2

                    Text {
                        text: "Duration (minutes)"
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontSM
                        font.weight: Font.Medium
                        color: Theme.textSecondary
                    }

                    RowLayout {
                        spacing: Theme.spaceMD

                        SpinBox {
                            id: durationField
                            from: 1
                            to: 180
                            value: app.examDuration
                        }

                        Text {
                            text: "Allowed range: 1 to 180 minutes"
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.fontXS
                            color: Theme.textSecondary
                        }
                    }
                }

                // Real Question Count Info
                Rectangle {
                    Layout.fillWidth: true
                    implicitHeight: infoText.implicitHeight + Theme.spaceMD
                    radius: Theme.radiusSM
                    color: Theme.bgInput
                    border.width: 1
                    border.color: Theme.borderSubtle

                    Text {
                        id: infoText
                        anchors.fill: parent
                        anchors.margins: Theme.spaceSM + 2
                        text: app.questionCount + " question(s) from the bank will be shuffled when a student starts the exam."
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontSM
                        color: Theme.textSecondary
                        wrapMode: Text.WordWrap
                    }
                }

                // Validation / Save Status Message
                Text {
                    id: statusMessage
                    property bool isError: false
                    Layout.fillWidth: true
                    visible: text !== ""
                    text: ""
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontSM
                    color: isError ? Theme.danger : Theme.success
                    wrapMode: Text.WordWrap
                }

                RowLayout {
                    Layout.fillWidth: true
                    Layout.topMargin: Theme.spaceXS

                    AppButton {
                        text: "Save Settings"
                        variant: "primary"
                        onClicked: saveSettings()
                    }

                    Item { Layout.fillWidth: true }
                }
            }
        }

        Item { Layout.fillHeight: true }
    }

    function saveSettings() {
        var trimmed = titleField.text.trim()
        if (trimmed.length === 0) {
            statusMessage.isError = true
            statusMessage.text = "Examination title cannot be empty."
            return
        }
        if (durationField.value < 1 || durationField.value > 180) {
            statusMessage.isError = true
            statusMessage.text = "Duration must be between 1 and 180 minutes."
            return
        }

        if (app.configureExam(trimmed, durationField.value)) {
            statusMessage.isError = false
            statusMessage.text = "Examination settings saved."
        } else {
            statusMessage.isError = true
            statusMessage.text = "Unable to save examination settings."
        }
    }
}
