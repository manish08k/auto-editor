import QtQuick
import QtQuick.Controls

// Multi-track timeline strip. A production version binds to a QAbstractListModel
// exposing AppController's tracks/clips; this is the visual shell + playhead scrubbing.
Rectangle {
    id: root
    color: "#141518"

    property real pixelsPerSecond: 40

    Flickable {
        anchors.fill: parent
        contentWidth: Math.max(width, (appController.durationMicros / 1000000) * root.pixelsPerSecond + 200)
        contentHeight: height
        clip: true

        Column {
            width: parent.width

            Repeater {
                model: ["V1", "A1"]
                delegate: Rectangle {
                    width: parent.width
                    height: 90
                    color: index % 2 === 0 ? "#1c1d21" : "#18191c"
                    border.color: "#2a2b2f"

                    Label { text: modelData; color: "#9aa0a6"; anchors.left: parent.left; anchors.top: parent.top; leftPadding: 6 }

                    MouseArea {
                        anchors.fill: parent
                        onClicked: (mouse) => appController.seek((mouse.x / root.pixelsPerSecond) * 1000000)
                        onDoubleClicked: appController.splitClipAtPlayhead(modelData)
                    }
                }
            }
        }

        Rectangle {
            id: playhead
            width: 2
            height: parent.height
            color: "#e8412e"
            x: (appController.currentTimeMicros / 1000000) * root.pixelsPerSecond
        }
    }
}
