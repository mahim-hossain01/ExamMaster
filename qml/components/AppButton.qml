import QtQuick
import QtQuick.Layouts
import MCQMaster

// Reusable Button with Primary, Secondary, Danger, Ghost, and Round Icon Variants
Rectangle {
    id: root
    property string text: ""
    property string iconName: ""
    property string variant: "primary" // "primary" | "secondary" | "danger" | "ghost" | "roundPlus"
    property bool enabledState: true

    signal clicked()

    readonly property bool isRound: variant === "roundPlus"
    implicitWidth: isRound ? 38 : contentRow.implicitWidth + Theme.spaceLG
    implicitHeight: isRound ? 38 : 40
    radius: isRound ? Theme.radiusPill : Theme.radiusSM
    opacity: enabledState ? 1.0 : 0.45

    color: {
        if (!enabledState) {
            return variant === "secondary" || variant === "ghost" ? Theme.bgSelected : Theme.accent
        }
        if (variant === "primary" || variant === "roundPlus") {
            return mouseArea.pressed ? Theme.accentPressed
                 : (mouseArea.containsMouse ? Theme.accentHover : Theme.accent)
        }
        if (variant === "danger") {
            return mouseArea.pressed ? Theme.dangerHover
                 : (mouseArea.containsMouse ? Theme.dangerHover : Theme.danger)
        }
        if (variant === "secondary") {
            return mouseArea.pressed ? Theme.bgHover
                 : (mouseArea.containsMouse ? Theme.borderSubtle : Theme.bgSelected)
        }
        return mouseArea.containsMouse ? Theme.bgSelected : "transparent"
    }

    Behavior on color {
        ColorAnimation { duration: Theme.transitionMs }
    }

    RowLayout {
        id: contentRow
        anchors.centerIn: parent
        spacing: Theme.spaceSM

        LineIcon {
            visible: root.iconName !== "" || root.isRound
            name: root.isRound ? "plus" : root.iconName
            size: root.isRound ? 18 : 16
            iconColor: (root.variant === "primary" || root.variant === "danger" || root.isRound)
                       ? Theme.textOnAccent
                       : Theme.textPrimary
        }

        Text {
            visible: root.text !== "" && !root.isRound
            text: root.text
            font.family: Theme.fontFamily
            font.pixelSize: Theme.fontMD
            font.weight: Font.Medium
            color: (root.variant === "primary" || root.variant === "danger")
                   ? Theme.textOnAccent
                   : Theme.textPrimary
        }
    }

    MouseArea {
        id: mouseArea
        anchors.fill: parent
        enabled: root.enabledState
        hoverEnabled: true
        cursorShape: root.enabledState ? Qt.PointingHandCursor : Qt.ArrowCursor
        onClicked: root.clicked()
    }
}
