import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Rectangle {
    height: 60
    color: root.surfaceColor
    border.color: root.borderColor
    border.width: 1
    radius: 5

    RowLayout {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 15

        Text {
            text: "Camera IP:"
            font.pixelSize: 12
            font.bold: true
            color: root.textColor
        }

        TextField {
            id: ipAddressField
            Layout.preferredWidth: 150
            text: cameraViewModel.ipAddress
            placeholderText: "192.168.1.100"
            enabled: !cameraViewModel.streaming
            color: root.textColor
            placeholderTextColor: "#888888"

            background: Rectangle {
                color: root.surfaceColor
                border.color: root.borderColor
                border.width: 1
                radius: 3
            }

            onTextChanged: {
                cameraViewModel.ipAddress = text
            }
        }

        Text {
            text: "Port:"
            font.pixelSize: 12
            font.bold: true
            color: root.textColor
        }

        SpinBox {
            id: portSpinBox
            Layout.preferredWidth: 100
            from: 1
            to: 65535
            value: cameraViewModel.port
            enabled: !cameraViewModel.streaming

            background: Rectangle {
                color: root.surfaceColor
                border.color: root.borderColor
                border.width: 1
                radius: 3
            }

            contentItem: TextInput {
                text: portSpinBox.textFromValue(portSpinBox.value, portSpinBox.locale)
                color: root.textColor
                horizontalAlignment: Qt.AlignHCenter
                verticalAlignment: Qt.AlignVCenter
            }

            onValueChanged: {
                cameraViewModel.port = value
            }
        }

        Button {
            id: streamButton
            text: cameraViewModel.streamButtonText
            Layout.preferredWidth: 120

            background: Rectangle {
                color: cameraViewModel.streaming ? root.errorColor : "green"
                radius: 5
                border.color: root.borderColor
                border.width: 1
            }

            contentItem: Text {
                text: streamButton.text
                color: root.textColor
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                font.bold: true
            }

            onClicked: {
                cameraViewModel.toggleStream()
            }

            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                acceptedButtons: Qt.NoButton
            }
            hoverEnabled: false
        }

        Item {
            Layout.fillWidth: true
        }

        // Camera status and frame info
        Column {
            spacing: 2

            Text {
                text: cameraViewModel.cameraStatus
                font.pixelSize: 10
                color: cameraViewModel.streaming ? root.successColor : root.errorColor
            }

            Text {
                text: cameraViewModel.streaming ?
                      "Frames: " + cameraViewModel.frameCount + " | FPS: " + cameraViewModel.frameRate.toFixed(1) : ""
                font.pixelSize: 9
                color: "#aaaaaa"
            }
        }
    }
}
