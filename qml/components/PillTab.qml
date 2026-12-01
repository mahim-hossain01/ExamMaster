import QtQuick
import MCQMaster

// Small Rounded Pill Tab
Rectangle {
    id: root
    property string text: ""
    property bool active: false

    signal clicked()

    implicitWidth: label.implicitWidth + Theme.spaceLG
    implicitHeight: 34
    radius: Theme.radiusPill
    color: active ? Theme.accentSoft : (mouseArea.containsMouse ? Theme.bgSelected : Theme.bgSelected)
    opacity: (!active && mouseArea.containsMouse) ? 0.85 : 1.0

    Behavior on color {
        ColorAnimation { duration: Theme.transitionMs }
    }

    Text {
        id: label
        anchors.centerIn: parent
        text: root.text
        font.family: Theme.fontFamily
        font.pixelSize: Theme.fontSM
        font.weight: Font.Medium
        color: root.active ? Theme.accent : Theme.textSecondary
    }

    MouseArea {
        id: mouseArea
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onClicked: root.clicked()
    }
}
