import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import MCQMaster
import "components"

// Question Management Screen with Table, Selection, Add/Edit Dialog, and Delete Confirmation
Page {
    id: root
    signal backRequested()

    // Selected Question IDs for Bulk Delete
    property var selectedIds: []
    property int pendingDeleteId: -1
    property bool pendingBulkDelete: false

    // Filter Mode: "all" | "single" | "multi"
    property string activeFilter: "all"

    // Filtered Questions List
    readonly property var filteredQuestions: {
        var list = app.questions || []
        if (activeFilter === "all") return list
        var out = []
        for (var i = 0; i < list.length; i++) {
            var m = list[i].marks || 1
            if (activeFilter === "single" && m === 1) out.push(list[i])
            else if (activeFilter === "multi" && m > 1) out.push(list[i])
        }
        return out
    }

    background: Rectangle { color: "transparent" }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: Theme.spaceXL
        spacing: Theme.spaceMD

        // Top Header with Round "+" Button on Left of Title
        RowLayout {
            Layout.fillWidth: true
            spacing: Theme.spaceMD

            AppButton {
                variant: "roundPlus"
                onClicked: questionDialog.openNew()
            }

            Text {
                text: "Manage Questions"
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontTitle
                font.weight: Font.Bold
                color: Theme.textPrimary
            }

            Item { Layout.fillWidth: true }

            Text {
                text: app.questionCount + " total"
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSM
                color: Theme.textSecondary
            }
        }

        // Filter Pill Tabs + Bulk Delete Action Bar
        RowLayout {
            Layout.fillWidth: true
            spacing: Theme.spaceSM

            PillTab {
                text: "All (" + app.questionCount + ")"
                active: root.activeFilter === "all"
                onClicked: root.activeFilter = "all"
            }

            PillTab {
                text: "1 Mark"
                active: root.activeFilter === "single"
                onClicked: root.activeFilter = "single"
            }

            PillTab {
                text: "2+ Marks"
                active: root.activeFilter === "multi"
                onClicked: root.activeFilter = "multi"
            }

            Item { Layout.fillWidth: true }

            // Shown Only When Rows Are Checked
            RowLayout {
                visible: root.selectedIds.length > 0
                spacing: Theme.spaceSM

                Text {
                    text: root.selectedIds.length + " selected"
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontSM
                    color: Theme.textSecondary
                }

                AppButton {
                    text: "Delete selected"
                    variant: "danger"
                    iconName: "trash"
                    onClicked: {
                        root.pendingBulkDelete = true
                        confirmDeleteDialog.title = "Delete Selected Questions"
                        confirmDeleteDialog.message = "Are you sure you want to delete " + root.selectedIds.length + " selected question(s)? This cannot be undone."
                        confirmDeleteDialog.open()
                    }
                }
            }
        }

        // Table Header Row
        Rectangle {
            Layout.fillWidth: true
            height: 40
            color: "transparent"

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: Theme.spaceMD
                anchors.rightMargin: Theme.spaceMD
                spacing: Theme.spaceMD

                // Select All Checkbox
                Rectangle {
                    Layout.preferredWidth: 18
                    Layout.preferredHeight: 18
                    radius: Theme.radiusCheckbox
                    readonly property bool allChecked: root.filteredQuestions.length > 0 && root.selectedIds.length === root.filteredQuestions.length
                    color: allChecked ? Theme.accent : "transparent"
                    border.width: 1.5
                    border.color: allChecked ? Theme.accent : Theme.textSecondary

                    LineIcon {
                        anchors.centerIn: parent
                        visible: parent.allChecked
                        name: "check"
                        size: 12
                        iconColor: Theme.textOnAccent
                    }

                    MouseArea {
                        anchors.fill: parent
                        anchors.margins: -6
                        cursorShape: Qt.PointingHandCursor
                        onClicked: root.toggleSelectAll()
                    }
                }

                Text {
                    Layout.fillWidth: true
                    Layout.preferredWidth: 260
                    text: "QUESTION"
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontXS
                    font.weight: Font.DemiBold
                    color: Theme.textSecondary
                }

                Text {
                    Layout.fillWidth: true
                    Layout.preferredWidth: 200
                    text: "OPTIONS"
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontXS
                    font.weight: Font.DemiBold
                    color: Theme.textSecondary
                }

                Text {
                    Layout.preferredWidth: 84
                    text: "CORRECT"
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontXS
                    font.weight: Font.DemiBold
                    color: Theme.textSecondary
                }

                Text {
                    Layout.preferredWidth: 84
                    text: "ACTIONS"
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontXS
                    font.weight: Font.DemiBold
                    color: Theme.textSecondary
                }
            }

            Rectangle {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                height: 1
                color: Theme.borderSubtle
            }
        }

        // Empty State
        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true
            visible: root.filteredQuestions.length === 0

            ColumnLayout {
                anchors.centerIn: parent
                spacing: Theme.spaceMD

                Text {
                    Layout.alignment: Qt.AlignHCenter
                    text: app.questionCount === 0 ? "No questions yet" : "No matching questions"
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontLG
                    font.weight: Font.DemiBold
                    color: Theme.textPrimary
                }

                Text {
                    Layout.alignment: Qt.AlignHCenter
                    text: app.questionCount === 0
                          ? "Add your first multiple-choice question to build the exam."
                          : "Try switching the filter tab above."
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontSM
                    color: Theme.textSecondary
                }

                AppButton {
                    Layout.alignment: Qt.AlignHCenter
                    visible: app.questionCount === 0
                    text: "Add Question"
                    iconName: "plus"
                    variant: "primary"
                    onClicked: questionDialog.openNew()
                }
            }
        }

        // Questions Table ListView
        ListView {
            id: questionListView
            Layout.fillWidth: true
            Layout.fillHeight: true
            visible: root.filteredQuestions.length > 0
            clip: true
            model: root.filteredQuestions

            delegate: QuestionRow {
                required property var modelData
                questionData: modelData
                checked: root.selectedIds.indexOf(modelData.id) !== -1

                onToggleChecked: root.toggleId(modelData.id)
                onEditClicked: questionDialog.openEdit(modelData)
                onDeleteClicked: {
                    root.pendingBulkDelete = false
                    root.pendingDeleteId = modelData.id
                    confirmDeleteDialog.title = "Delete Question"
                    confirmDeleteDialog.message = "Are you sure you want to delete question #" + modelData.id + "?"
                    confirmDeleteDialog.open()
                }
            }
        }
    }

    // Add / Edit Question Modal Dialog
    Popup {
        id: questionDialog
        property int editingId: -1
        property int selectedCorrectIndex: 0

        modal: true
        focus: true
        anchors.centerIn: Overlay.overlay
        width: Math.min(540, Overlay.overlay ? Overlay.overlay.width - 48 : 540)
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
                text: questionDialog.editingId === -1 ? "Add Question" : "Edit Question #" + questionDialog.editingId
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontLG
                font.weight: Font.Bold
                color: Theme.textPrimary
            }

            AppTextField {
                id: dlgQuestionText
                Layout.fillWidth: true
                label: "Question"
                placeholderText: "Enter the question text"
            }

            GridLayout {
                Layout.fillWidth: true
                columns: 2
                columnSpacing: Theme.spaceSM
                rowSpacing: Theme.spaceSM

                AppTextField { id: dlgOptA; Layout.fillWidth: true; label: "Option A"; placeholderText: "First option" }
                AppTextField { id: dlgOptB; Layout.fillWidth: true; label: "Option B"; placeholderText: "Second option" }
                AppTextField { id: dlgOptC; Layout.fillWidth: true; label: "Option C"; placeholderText: "Third option" }
                AppTextField { id: dlgOptD; Layout.fillWidth: true; label: "Option D"; placeholderText: "Fourth option" }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: Theme.spaceMD

                ColumnLayout {
                    spacing: Theme.spaceXS
                    Text {
                        text: "Correct Answer"
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontSM
                        color: Theme.textSecondary
                    }
                    RowLayout {
                        spacing: Theme.spaceXS
                        Repeater {
                            model: ["A", "B", "C", "D"]
                            delegate: PillTab {
                                required property string modelData
                                required property int index
                                text: modelData
                                active: questionDialog.selectedCorrectIndex === index
                                onClicked: questionDialog.selectedCorrectIndex = index
                            }
                        }
                    }
                }

                Item { Layout.fillWidth: true }

                ColumnLayout {
                    spacing: Theme.spaceXS
                    Text {
                        text: "Marks"
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontSM
                        color: Theme.textSecondary
                    }
                    SpinBox {
                        id: dlgMarks
                        from: 1
                        to: 20
                        value: 1
                    }
                }
            }

            Text {
                id: dlgError
                Layout.fillWidth: true
                visible: text !== ""
                text: ""
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSM
                color: Theme.danger
                wrapMode: Text.WordWrap
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: Theme.spaceSM
                Item { Layout.fillWidth: true }

                AppButton {
                    text: "Cancel"
                    variant: "secondary"
                    onClicked: questionDialog.close()
                }

                AppButton {
                    text: questionDialog.editingId === -1 ? "Add Question" : "Save Changes"
                    variant: "primary"
                    onClicked: questionDialog.save()
                }
            }
        }

        function openNew() {
            editingId = -1
            dlgQuestionText.text = ""
            dlgOptA.text = ""
            dlgOptB.text = ""
            dlgOptC.text = ""
            dlgOptD.text = ""
            selectedCorrectIndex = 0
            dlgMarks.value = 1
            dlgError.text = ""
            open()
        }

        function openEdit(q) {
            editingId = q.id
            dlgQuestionText.text = q.text
            dlgOptA.text = q.options[0] || ""
            dlgOptB.text = q.options[1] || ""
            dlgOptC.text = q.options[2] || ""
            dlgOptD.text = q.options[3] || ""
            selectedCorrectIndex = q.correctIndex
            dlgMarks.value = q.marks
            dlgError.text = ""
            open()
        }

        function save() {
            var options = [dlgOptA.text, dlgOptB.text, dlgOptC.text, dlgOptD.text]
            var ok = editingId === -1
                ? app.addQuestion(dlgQuestionText.text, options, selectedCorrectIndex, dlgMarks.value)
                : app.updateQuestion(editingId, dlgQuestionText.text, options, selectedCorrectIndex, dlgMarks.value)

            if (ok) {
                close()
            } else {
                dlgError.text = "Please enter the question text and all four options."
            }
        }
    }

    // Delete Confirmation Dialog
    ConfirmDialog {
        id: confirmDeleteDialog
        confirmText: "Delete"
        destructive: true
        onConfirmed: {
            if (root.pendingBulkDelete) {
                app.deleteQuestions(root.selectedIds)
                root.selectedIds = []
            } else if (root.pendingDeleteId !== -1) {
                app.deleteQuestion(root.pendingDeleteId)
                root.removeId(root.pendingDeleteId)
            }
        }
    }

    function toggleId(id) {
        var copy = selectedIds.slice()
        var idx = copy.indexOf(id)
        if (idx === -1) copy.push(id)
        else copy.splice(idx, 1)
        selectedIds = copy
    }

    function removeId(id) {
        var copy = selectedIds.slice()
        var idx = copy.indexOf(id)
        if (idx !== -1) {
            copy.splice(idx, 1)
            selectedIds = copy
        }
    }

    function toggleSelectAll() {
        var list = filteredQuestions
        if (selectedIds.length === list.length && list.length > 0) {
            selectedIds = []
        } else {
            var all = []
            for (var i = 0; i < list.length; i++) {
                all.push(list[i].id)
            }
            selectedIds = all
        }
    }
}
