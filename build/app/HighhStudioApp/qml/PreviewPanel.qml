import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Video preview + transport controls (spec: Play/Pause/Frame-step/Speed/Fullscreen).
Rectangle {
    color: "#000000"

    Image {
        id: frameImage
        anchors.fill: parent
        anchors.margins: 8
        fillMode: Image.PreserveAspectFit
        cache: false

        Connections {
            target: appController
            function onFrameReady(image) { frameImage.source = "" ; frameImage.source = image }
        }
    }

    RowLayout {
        anchors.bottom: parent.bottom
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottomMargin: 12
        spacing: 8

        Button { text: "|<"; onClicked: appController.stepFrame(-1) }
        Button {
            text: appController.isPlaying ? "Pause" : "Play"
            onClicked: appController.isPlaying ? appController.pause() : appController.play()
        }
        Button { text: ">|"; onClicked: appController.stepFrame(1) }

        Label {
            color: "white"
            text: Math.floor(appController.currentTimeMicros / 1000000) + "s / " +
                  Math.floor(appController.durationMicros / 1000000) + "s"
        }
    }
}
