import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import MCQMaster

// Styled Dark Text Field with Optional Password Toggle and Error State
ColumnLayout {
    id: root
    property string label: ""
    property alias text: input.text
    property string placeholderText: ""
    property bool isPassword: false
    property bool showPassword: false
    property bool hasError: false

    signal accepted()

    spacing: Theme.spaceXS + 2

    Text {
        visible: root.label !== ""
        text: root.label
        font.family: Theme.fontFamily
        font.pixelSize: Theme.fontSM
        font.weight: Font.Medium
        color: Theme.textSecondary
    }

    Rectangle {
        Layout.fillWidth: true
        implicitHeight: 42
        radius: Theme.radiusSM
        color: Theme.bgInput
        border.width: 1
        border.color: root.hasError
                      ? Theme.danger
                      : (input.activeFocus ? Theme.borderFocus : Theme.borderSubtle)

        Behavior on border.color {
            ColorAnimation { duration: Theme.transitionMs }
        }

        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: Theme.spaceMD - 2
            anchors.rightMargin: Theme.spaceSM
            spacing: Theme.spaceSM

            TextInput {
                id: input
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignVCenter
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontMD
                color: Theme.textPrimary
                selectionColor: Theme.accent
                selectedTextColor: Theme.textOnAccent
                echoMode: (root.isPassword && !root.showPassword) ? TextInput.Password : TextInput.Normal
                clip: true

                onAccepted: root.accepted()

                Text {
                    anchors.fill: parent
                    verticalAlignment: Text.AlignVCenter
                    text: root.placeholderText
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontMD
                    color: Theme.textSecondary
                    visible: input.text.length === 0 && !input.activeFocus
                    elide: Text.ElideRight
                }
            }

            // Password Show/Hide Toggle
            Item {
                visible: root.isPassword
                implicitWidth: 28
                implicitHeight: 28
                Layout.alignment: Qt.AlignVCenter

                LineIcon {
                    anchors.centerIn: parent
                    name: root.showPassword ? "eye-off" : "eye"
                    size: 16
                    iconColor: eyeMouse.containsMouse ? Theme.textPrimary : Theme.textSecondary
                }

                MouseArea {
                    id: eyeMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: root.showPassword = !root.showPassword
                }
            }
        }
    }
}
