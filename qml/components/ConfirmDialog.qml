import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import MCQMaster

// Reusable Confirmation Dialog
Popup {
    id: root
    property string title: "Confirm Action"
    property string message: "Are you sure you want to continue?"
    property string confirmText: "Confirm"
    property string cancelText: "Cancel"
    property bool destructive: true

    signal confirmed()
    signal cancelled()

    modal: true
    focus: true
    anchors.centerIn: Overlay.overlay
    width: Math.min(420, Overlay.overlay ? Overlay.overlay.width - 48 : 420)
    padding: Theme.spaceLG

    background: Rectangle {
        radius: Theme.radiusLG
        color: Theme.bgCard
        border.width: 1
        border.color: Theme.borderSubtle
    }

    Overlay.modal: Rectangle {
        color: Theme.bgOverlay
    }

    contentItem: ColumnLayout {
        spacing: Theme.spaceMD

        Text {
            Layout.fillWidth: true
            text: root.title
            font.family: Theme.fontFamily
            font.pixelSize: Theme.fontLG
            font.weight: Font.Bold
            color: Theme.textPrimary
            wrapMode: Text.WordWrap
        }

        Text {
            Layout.fillWidth: true
            text: root.message
            font.family: Theme.fontFamily
            font.pixelSize: Theme.fontMD
            color: Theme.textSecondary
            wrapMode: Text.WordWrap
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.topMargin: Theme.spaceSM
            spacing: Theme.spaceSM

            Item { Layout.fillWidth: true }

            AppButton {
                text: root.cancelText
                variant: "secondary"
                onClicked: {
                    root.cancelled()
                    root.close()
                }
            }

            AppButton {
                text: root.confirmText
                variant: root.destructive ? "danger" : "primary"
                onClicked: {
                    root.confirmed()
                    root.close()
                }
            }
        }
    }
}
