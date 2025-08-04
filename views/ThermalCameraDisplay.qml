import QtQuick 2.15
import QtQuick.Controls 2.15

Rectangle {
    height: 300
    color: root.backgroundColor
    border.color: root.borderColor
    border.width: 2
    radius: 8

    Column {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 10

        // Status and frame info
        Row {
            width: parent.width
            spacing: 20

            Text {
                text: thermalCameraViewModel.thermalCameraStatus
                font.pixelSize: 12
                color: thermalCameraViewModel.thermalStreaming ? root.successColor : root.errorColor
            }

            Text {
                text: thermalCameraViewModel.thermalStreaming ?
                      "Frames: " + thermalCameraViewModel.thermalFrameCount + " | FPS: " + thermalCameraViewModel.thermalFrameRate.toFixed(1) : ""
                font.pixelSize: 10
                color: "#aaaaaa"
            }
        }

        // Thermal video display
        Item {
            width: parent.width
            height: 250

            Image {
                id: thermalImage
                anchors.centerIn: parent
                fillMode: Image.PreserveAspectFit
                source: thermalCameraViewModel.currentThermalFrameUrl
                cache: false

                sourceSize.width: parent.width * 0.9
                sourceSize.height: parent.height * 0.9

                Rectangle {
                    anchors.fill: parent
                    color: "transparent"
                    border.color: thermalCameraViewModel.thermalStreaming ? "#FF6B35" : root.borderColor
                    border.width: 2
                    radius: 5
                    visible: thermalCameraViewModel.thermalStreaming
                }

                Text {
                    anchors.centerIn: parent
                    text: thermalCameraViewModel.thermalStreaming ? "" : "Thermal Camera Display\n\nConfigure IP and Port above,\nthen click 'Start Thermal'"
                    font.pixelSize: 14
                    color: "#888888"
                    horizontalAlignment: Text.AlignHCenter
                    lineHeight: 1.5
                    visible: !thermalCameraViewModel.thermalStreaming
                }
            }

            BusyIndicator {
                anchors.centerIn: parent
                running: thermalCameraViewModel.thermalCameraStatus.indexOf("Connecting") >= 0
                visible: running
            }
        }
    }
}
