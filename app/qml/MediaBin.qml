import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Imported media library panel (spec: drag & drop import, thumbnails).
Rectangle {
    color: "#1c1d21"

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 8

        Label { text: "Media Bin"; color: "white"; font.bold: true }

        Button {
            text: "Import Files…"
            Layout.fillWidth: true
            onClicked: appController.importFiles([])
        }

        ListView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            model: 0 // bind to a real media-bin model exposed from AppController
            delegate: Label { text: "clip " + index; color: "#9aa0a6" }
        }
    }

    DropArea {
        anchors.fill: parent
        onDropped: (drop) => { if (drop.hasUrls) appController.importFiles(drop.urls) }
    }
}
