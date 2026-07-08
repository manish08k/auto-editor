import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs

ApplicationWindow {
    id: root
    width: 1440
    height: 900
    visible: true
    title: "Highh Studio"
    color: "#1e1f22"

    // Set right before opening exportDialog so its onAccepted handler knows
    // which RenderSettings preset to hand to AppController::exportWithProfile.
    property string pendingExportProfile: "YouTube 1080p"

    Connections {
        target: appController
        function onStatusMessage(message) { statusBar.text = message }
        function onErrorOccurred(message) { statusBar.text = "Error: " + message }
    }

    menuBar: MenuBar {
        Menu {
            title: "File"
            MenuItem { text: "Import Media…"; onTriggered: importDialog.open() }
            MenuItem { text: "Save Project…"; onTriggered: saveProjectDialog.open() }
            MenuItem { text: "Open Project…"; onTriggered: openProjectDialog.open() }
            MenuSeparator {}
            Menu {
                title: "Export"
                MenuItem { text: "YouTube 1080p…"; onTriggered: { root.pendingExportProfile = "YouTube 1080p"; exportDialog.open() } }
                MenuItem { text: "YouTube 4K…"; onTriggered: { root.pendingExportProfile = "YouTube 4K"; exportDialog.open() } }
                MenuItem { text: "Instagram Reel…"; onTriggered: { root.pendingExportProfile = "Instagram Reel"; exportDialog.open() } }
                MenuItem { text: "TikTok…"; onTriggered: { root.pendingExportProfile = "TikTok"; exportDialog.open() } }
                MenuItem { text: "LinkedIn…"; onTriggered: { root.pendingExportProfile = "LinkedIn"; exportDialog.open() } }
            }
        }
        Menu {
            title: "Edit"
            MenuItem { text: "Undo"; onTriggered: appController.undo() }
            MenuItem { text: "Redo"; onTriggered: appController.redo() }
        }
        Menu {
            title: "Automation"
            MenuItem { text: "Apply Rules to V1…"; onTriggered: ruleDialog.open() }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 1

            MediaBin {
                Layout.preferredWidth: 280
                Layout.fillHeight: true
                onImportRequested: importDialog.open()
            }

            PreviewPanel {
                Layout.fillWidth: true
                Layout.fillHeight: true
            }

            InspectorPanel {
                Layout.preferredWidth: 300
                Layout.fillHeight: true
            }
        }

        Timeline {
            Layout.fillWidth: true
            Layout.preferredHeight: 240
        }

        Label {
            id: statusBar
            Layout.fillWidth: true
            leftPadding: 8
            text: "Ready."
            color: "#9aa0a6"
            background: Rectangle { color: "#141518" }
        }
    }

    FileDialog {
        id: importDialog
        title: "Import Media"
        fileMode: FileDialog.OpenFiles
        nameFilters: [
            "Media files (*.mp4 *.mov *.mkv *.avi *.mp3 *.wav *.png *.jpg *.jpeg)",
            "All files (*)"
        ]
        onAccepted: appController.importFiles(selectedFiles)
    }

    FileDialog {
        id: saveProjectDialog
        title: "Save Project"
        fileMode: FileDialog.SaveFile
        nameFilters: ["Highh Studio project (*.highhproj)"]
        defaultSuffix: "highhproj"
        onAccepted: appController.saveProject(selectedFile.toString().replace("file://", ""))
    }

    FileDialog {
        id: openProjectDialog
        title: "Open Project"
        fileMode: FileDialog.OpenFile
        nameFilters: ["Highh Studio project (*.highhproj)"]
        onAccepted: appController.loadProject(selectedFile.toString().replace("file://", ""))
    }

    FileDialog {
        id: exportDialog
        title: "Export Video"
        fileMode: FileDialog.SaveFile
        nameFilters: ["MP4 video (*.mp4)"]
        defaultSuffix: "mp4"
        onAccepted: appController.exportWithProfile(
            root.pendingExportProfile, selectedFile.toString().replace("file://", ""))
    }

    // Automation rules still use a hardcoded example script — a real rule
    // editor (multi-line TextArea + Apply button, matching the automation/
    // RuleParser grammar) is the natural next step here, not a FileDialog.
    Item {
        id: ruleDialog
        function open() {
            appController.applyAutomationRules(
                "WHEN silence > 500ms\nCUT\n\nWHEN scene_change\nADD_TRANSITION fade", "V1")
        }
    }
}
