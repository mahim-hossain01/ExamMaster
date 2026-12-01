import QtQuick
import QtQuick.Layouts
import MCQMaster

// Pill-Shaped Sidebar Navigation Item
Rectangle {
    id: root
    property string text: ""
    property string iconName: "dashboard"
    property bool active: false
    property bool danger: false

    signal clicked()

    Layout.fillWidth: true
    implicitHeight: 44
    radius: Theme.radiusPill
    color: active ? Theme.bgSelected : (mouseArea.containsMouse ? Theme.bgHover : "transparent")

    Behavior on color {
        ColorAnimation { duration: Theme.transitionMs }
    }

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: Theme.spaceMD
        anchors.rightMargin: Theme.spaceMD
        spacing: Theme.spaceSM + 4

        LineIcon {
            name: root.iconName
            size: 18
            iconColor: root.danger
                       ? Theme.danger
                       : (root.active ? Theme.textPrimary : Theme.textSecondary)
        }

        Text {
            Layout.fillWidth: true
            text: root.text
            font.family: Theme.fontFamily
            font.pixelSize: Theme.fontMD
            font.weight: root.active ? Font.DemiBold : Font.Medium
            color: root.danger
                   ? Theme.danger
                   : (root.active ? Theme.textPrimary : Theme.textSecondary)
            elide: Text.ElideRight
        }
    }

    MouseArea {
        id: mouseArea
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onClicked: root.clicked()
    }
}
