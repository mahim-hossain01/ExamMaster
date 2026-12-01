import QtQuick
import MCQMaster

// Minimalist Vector Line Icon Rendered via QtQuick Canvas (Zero Extra Dependencies)
Item {
    id: root
    property string name: "dashboard"
    property color iconColor: Theme.textSecondary
    property int size: 18

    implicitWidth: size
    implicitHeight: size

    onNameChanged: canvas.requestPaint()
    onIconColorChanged: canvas.requestPaint()

    Canvas {
        id: canvas
        anchors.fill: parent
        antialiasing: true

        onPaint: {
            var ctx = getContext("2d")
            ctx.reset()
            ctx.strokeStyle = root.iconColor
            ctx.fillStyle = root.iconColor
            ctx.lineWidth = Math.max(1.5, root.size / 12)
            ctx.lineCap = "round"
            ctx.lineJoin = "round"

            var s = root.size / 24.0
            ctx.scale(s, s)
            ctx.beginPath()

            if (root.name === "dashboard") {
                ctx.roundedRect(3, 3, 7, 9, 1.5, 1.5)
                ctx.roundedRect(14, 3, 7, 5, 1.5, 1.5)
                ctx.roundedRect(14, 12, 7, 9, 1.5, 1.5)
                ctx.roundedRect(3, 16, 7, 5, 1.5, 1.5)
            } else if (root.name === "questions") {
                ctx.moveTo(8, 6); ctx.lineTo(21, 6)
                ctx.moveTo(8, 12); ctx.lineTo(21, 12)
                ctx.moveTo(8, 18); ctx.lineTo(21, 18)
                ctx.moveTo(3, 6); ctx.lineTo(4, 6)
                ctx.moveTo(3, 12); ctx.lineTo(4, 12)
                ctx.moveTo(3, 18); ctx.lineTo(4, 18)
            } else if (root.name === "settings") {
                ctx.arc(12, 12, 3, 0, Math.PI * 2)
                ctx.moveTo(12, 2); ctx.lineTo(12, 5)
                ctx.moveTo(12, 19); ctx.lineTo(12, 22)
                ctx.moveTo(2, 12); ctx.lineTo(5, 12)
                ctx.moveTo(19, 12); ctx.lineTo(22, 12)
                ctx.moveTo(4.9, 4.9); ctx.lineTo(7, 7)
                ctx.moveTo(17, 17); ctx.lineTo(19.1, 19.1)
                ctx.moveTo(19.1, 4.9); ctx.lineTo(17, 7)
                ctx.moveTo(7, 17); ctx.lineTo(4.9, 19.1)
            } else if (root.name === "results") {
                ctx.moveTo(18, 20); ctx.lineTo(18, 10)
                ctx.moveTo(12, 20); ctx.lineTo(12, 4)
                ctx.moveTo(6, 20); ctx.lineTo(6, 14)
            } else if (root.name === "logout") {
                ctx.moveTo(9, 21); ctx.lineTo(5, 21); ctx.lineTo(5, 3); ctx.lineTo(9, 3)
                ctx.moveTo(16, 17); ctx.lineTo(21, 12); ctx.lineTo(16, 7)
                ctx.moveTo(21, 12); ctx.lineTo(9, 12)
            } else if (root.name === "plus") {
                ctx.moveTo(12, 5); ctx.lineTo(12, 19)
                ctx.moveTo(5, 12); ctx.lineTo(19, 12)
            } else if (root.name === "edit") {
                ctx.moveTo(12, 20); ctx.lineTo(21, 20)
                ctx.moveTo(16.5, 3.5); ctx.lineTo(20.5, 7.5); ctx.lineTo(7, 21); ctx.lineTo(3, 21); ctx.lineTo(3, 17); ctx.closePath()
            } else if (root.name === "trash") {
                ctx.moveTo(3, 6); ctx.lineTo(21, 6)
                ctx.moveTo(8, 6); ctx.lineTo(8, 4); ctx.lineTo(16, 4); ctx.lineTo(16, 6)
                ctx.moveTo(6, 6); ctx.lineTo(7, 20); ctx.lineTo(17, 20); ctx.lineTo(18, 6)
            } else if (root.name === "eye") {
                ctx.moveTo(2, 12); ctx.quadraticCurveTo(12, 4, 22, 12); ctx.quadraticCurveTo(12, 20, 2, 12)
                ctx.moveTo(15, 12); ctx.arc(12, 12, 3, 0, Math.PI * 2)
            } else if (root.name === "eye-off") {
                ctx.moveTo(2, 12); ctx.quadraticCurveTo(12, 4, 22, 12); ctx.quadraticCurveTo(12, 20, 2, 12)
                ctx.moveTo(3, 3); ctx.lineTo(21, 21)
            } else if (root.name === "check") {
                ctx.moveTo(5, 13); ctx.lineTo(9.5, 17.5); ctx.lineTo(19, 7)
            } else if (root.name === "clock") {
                ctx.arc(12, 12, 9, 0, Math.PI * 2)
                ctx.moveTo(12, 7); ctx.lineTo(12, 12); ctx.lineTo(15.5, 14)
            } else if (root.name === "logo") {
                ctx.roundedRect(3, 3, 18, 18, 4, 4)
                ctx.moveTo(8, 12); ctx.lineTo(11, 15); ctx.lineTo(16, 9)
            }

            ctx.stroke()
        }
    }
}
