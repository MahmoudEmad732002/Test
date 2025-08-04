import QtQuick 2.15
import QtQuick.Controls 2.15

Rectangle {
    color: root.backgroundColor
    border.color: root.borderColor
    border.width: 1
    radius: 5

    // Camera display area
    Item {
        anchors.fill: parent
        anchors.margins: 10

        Image {
            id: cameraImage
            anchors.centerIn: parent
            fillMode: Image.PreserveAspectFit
            source: cameraViewModel.currentFrameUrl
            cache: false

            sourceSize.width: parent.width * 0.9
            sourceSize.height: parent.height * 0.9

            Rectangle {
                anchors.fill: parent
                color: "transparent"
                border.color: cameraViewModel.streaming ? root.primaryColor : root.borderColor
                border.width: 2
                radius: 5
                visible: cameraViewModel.streaming
            }

            Text {
                anchors.centerIn: parent
                text: cameraViewModel.streaming ? "" : "Camera Stream Area\n\nConfigure IP and Port above, then click 'Start Stream'\nOr use the Test panel to send test frames"
                font.pixelSize: 16
                color: "#888888"
                horizontalAlignment: Text.AlignHCenter
                lineHeight: 1.5
                visible: !cameraViewModel.streaming
            }
        }

        BusyIndicator {
            anchors.centerIn: parent
            running: cameraViewModel.cameraStatus.indexOf("Connecting") >= 0
            visible: running
        }
    }
}
