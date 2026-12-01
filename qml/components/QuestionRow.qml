import QtQuick
import QtQuick.Layouts
import MCQMaster

// Table Row for Manage Questions (64px height, 5px checkbox, 1px divider)
Rectangle {
    id: root
    property var questionData: ({})
    property bool checked: false

    signal toggleChecked()
    signal editClicked()
    signal deleteClicked()

    width: ListView.view ? ListView.view.width : parent.width
    height: Theme.rowHeight
    color: rowMouse.containsMouse ? Theme.bgHover : "transparent"

    Behavior on color {
        ColorAnimation { duration: Theme.transitionMs }
    }

    MouseArea {
        id: rowMouse
        anchors.fill: parent
        hoverEnabled: true
        acceptedButtons: Qt.NoButton
    }

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: Theme.spaceMD
        anchors.rightMargin: Theme.spaceMD
        spacing: Theme.spaceMD

        // Square 5px-Radius Checkbox (Blue When Checked)
        Rectangle {
            id: checkbox
            Layout.preferredWidth: 18
            Layout.preferredHeight: 18
            radius: Theme.radiusCheckbox
            color: root.checked ? Theme.accent : "transparent"
            border.width: 1.5
            border.color: root.checked ? Theme.accent : Theme.textSecondary

            Behavior on color {
                ColorAnimation { duration: Theme.transitionMs }
            }

            LineIcon {
                anchors.centerIn: parent
                visible: root.checked
                name: "check"
                size: 12
                iconColor: Theme.textOnAccent
            }

            MouseArea {
                anchors.fill: parent
                anchors.margins: -6
                cursorShape: Qt.PointingHandCursor
                onClicked: root.toggleChecked()
            }
        }

        // Question Text
        Text {
            Layout.fillWidth: true
            Layout.preferredWidth: 260
            text: (questionData.id !== undefined ? questionData.id + ". " : "") + (questionData.text || "")
            font.family: Theme.fontFamily
            font.pixelSize: Theme.fontMD
            font.weight: Font.Medium
            color: Theme.textPrimary
            elide: Text.ElideRight
        }

        // Options Summary
        Text {
            Layout.fillWidth: true
            Layout.preferredWidth: 200
            text: {
                if (!questionData.options || questionData.options.length < 4) return ""
                return "A: " + questionData.options[0] + "  •  B: " + questionData.options[1]
                     + "  •  C: " + questionData.options[2] + "  •  D: " + questionData.options[3]
            }
            font.family: Theme.fontFamily
            font.pixelSize: Theme.fontXS
            color: Theme.textSecondary
            elide: Text.ElideRight
        }

        // Correct Answer Pill
        Rectangle {
            Layout.preferredWidth: 84
            Layout.preferredHeight: 28
            radius: Theme.radiusPill
            color: Theme.accentSoft

            Text {
                anchors.centerIn: parent
                text: {
                    var letters = ["A", "B", "C", "D"]
                    var idx = questionData.correctIndex !== undefined ? questionData.correctIndex : 0
                    return "Ans: " + (letters[idx] || "A")
                }
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontXS
                font.weight: Font.DemiBold
                color: Theme.accent
            }
        }

        // Row Actions (Edit / Delete)
        RowLayout {
            Layout.preferredWidth: 84
            spacing: Theme.spaceSM

            Rectangle {
                width: 34
                height: 34
                radius: Theme.radiusSM
                color: editMouse.containsMouse ? Theme.bgSelected : "transparent"

                LineIcon {
                    anchors.centerIn: parent
                    name: "edit"
                    size: 16
                    iconColor: editMouse.containsMouse ? Theme.textPrimary : Theme.textSecondary
                }

                MouseArea {
                    id: editMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: root.editClicked()
                }
            }

            Rectangle {
                width: 34
                height: 34
                radius: Theme.radiusSM
                color: delMouse.containsMouse ? Theme.dangerSoft : "transparent"

                LineIcon {
                    anchors.centerIn: parent
                    name: "trash"
                    size: 16
                    iconColor: delMouse.containsMouse ? Theme.danger : Theme.textSecondary
                }

                MouseArea {
                    id: delMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: root.deleteClicked()
                }
            }
        }
    }

    // 1px Bottom Divider
    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        height: 1
        color: Theme.borderSubtle
    }
}
