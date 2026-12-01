import QtQuick
import QtQuick.Layouts
import MCQMaster

// Clean Metric Card for Real Dashboard Statistics
Rectangle {
    id: root
    property string title: ""
    property string value: ""
    property string subtitle: ""
    property string iconName: "dashboard"

    Layout.fillWidth: true
    implicitHeight: 120
    radius: Theme.radiusLG
    color: Theme.bgCard
    border.width: 1
    border.color: Theme.borderSubtle

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: Theme.spaceMD + 4
        spacing: Theme.spaceSM

        RowLayout {
            Layout.fillWidth: true
            Text {
                Layout.fillWidth: true
                text: root.title
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSM
                font.weight: Font.Medium
                color: Theme.textSecondary
                elide: Text.ElideRight
            }
            LineIcon {
                name: root.iconName
                size: 16
                iconColor: Theme.textSecondary
            }
        }

        Text {
            Layout.fillWidth: true
            text: root.value
            font.family: Theme.fontFamily
            font.pixelSize: Theme.fontXL
            font.weight: Font.Bold
            color: Theme.textPrimary
            elide: Text.ElideRight
        }

        Text {
            Layout.fillWidth: true
            text: root.subtitle
            font.family: Theme.fontFamily
            font.pixelSize: Theme.fontXS
            color: Theme.textSecondary
            elide: Text.ElideRight
        }
    }
}
