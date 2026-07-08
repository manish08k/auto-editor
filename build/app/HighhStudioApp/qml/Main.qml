import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: root
    width: 1440
    height: 900
    visible: true
    title: "Highh Studio"
    color: "#1e1f22"

    Connections {
        target: appController
        function onStatusMessage(message) { statusBar.text = message }
        function onErrorOccurred(message) { statusBar.text = "Error: " + message }
    }

    menuBar: MenuBar {
        Menu {
            title: "File"
            MenuItem { text: "Import Media…"; onTriggered: importDialog.open() }
            MenuItem { text: "Save Project"; onTriggered: appController.saveProject("project.highhproj") }
            MenuItem { text: "Open Project"; onTriggered: appController.loadProject("project.highhproj") }
            MenuItem { text: "Export…"; onTriggered: exportDialog.open() }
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

    // File dialogs would use Qt.labs.platform / QtQuick.Dialogs FileDialog;
    // omitted here (needs the platform module) but importFiles(urls) below
    // is the integration point once wired to a real FileDialog's
    // `selectedFiles`.
    Item {
        id: importDialog
        function open() { appController.importFiles([]) }
    }
    Item {
        id: exportDialog
        function open() { appController.exportWithProfile("YouTube 1080p", "output.mp4") }
    }
    Item {
        id: ruleDialog
        function open() {
            appController.applyAutomationRules(
                "WHEN silence > 500ms\nCUT\n\nWHEN scene_change\nADD_TRANSITION fade", "V1")
        }
    }
}
