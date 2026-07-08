import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Property/effects inspector for the selected clip (spec: Crop, Resize,
// Rotate, Opacity, Color Correction sliders, Keyframe toggles, ...).
Rectangle {
    color: "#1c1d21"

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 8
        spacing: 10

        Label { text: "Inspector"; color: "white"; font.bold: true }

        Label { text: "Opacity"; color: "#9aa0a6" }
        Slider { from: 0; to: 1; value: 1; Layout.fillWidth: true }

        Label { text: "Brightness"; color: "#9aa0a6" }
        Slider { from: -100; to: 100; value: 0; Layout.fillWidth: true }

        Label { text: "Contrast"; color: "#9aa0a6" }
        Slider { from: -100; to: 100; value: 0; Layout.fillWidth: true }

        Label { text: "Speed"; color: "#9aa0a6" }
        Slider { from: 0.25; to: 4.0; value: 1.0; Layout.fillWidth: true }

        Item { Layout.fillHeight: true }
    }
}
