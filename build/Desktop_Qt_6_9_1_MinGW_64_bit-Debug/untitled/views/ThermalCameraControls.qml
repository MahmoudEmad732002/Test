import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Rectangle {
    height: 100
    color: root.backgroundColor
    border.color: root.borderColor
    border.width: 1
    radius: 8

    Column {
        anchors.fill: parent
        anchors.margins: 15
        spacing: 10

        Text {
            text: "THERMAL CAMERA CONTROLS"
            font.pixelSize: 14
            font.bold: true
            anchors.horizontalCenter: parent.horizontalCenter
            color: root.textColor
        }

        RowLayout {
            width: parent.width
            spacing: 10

            Text {
                text: "Thermal IP:"
                font.pixelSize: 12
                font.bold: true
                color: root.textColor
            }

            TextField {
                Layout.preferredWidth: 120
                text: thermalCameraViewModel.thermalIpAddress
                enabled: !thermalCameraViewModel.thermalStreaming
                color: root.textColor

                background: Rectangle {
                    color: root.surfaceColor
                    border.color: root.borderColor
                    border.width: 1
                    radius: 3
                }

                onTextChanged: {
                    thermalCameraViewModel.thermalIpAddress = text
                }
            }

            Text {
                text: "Port:"
                font.pixelSize: 12
                font.bold: true
                color: root.textColor
            }

            SpinBox {
                Layout.preferredWidth: 80
                from: 1
                to: 65535
                value: thermalCameraViewModel.thermalPort
                enabled: !thermalCameraViewModel.thermalStreaming

                background: Rectangle {
                    color: root.surfaceColor
                    border.color: root.borderColor
                    border.width: 1
                    radius: 3
                }

                contentItem: TextInput {
                    text: parent.textFromValue(parent.value, parent.locale)
                    color: root.textColor
                    horizontalAlignment: Qt.AlignHCenter
                    verticalAlignment: Qt.AlignVCenter
                }

                onValueChanged: {
                    thermalCameraViewModel.thermalPort = value
                }
            }

            Button {
                text: thermalCameraViewModel.thermalStreamButtonText
                Layout.preferredWidth: 100

                background: Rectangle {
                    color: thermalCameraViewModel.thermalStreaming ? root.errorColor : "green"
                    radius: 5
                    border.color: root.borderColor
                    border.width: 1
                }

                contentItem: Text {
                    text: parent.text
                    color: root.textColor
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.bold: true
                }

                onClicked: {
                    thermalCameraViewModel.toggleThermalStream()
                }

                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    acceptedButtons: Qt.NoButton
                }
                hoverEnabled: false
            }
        }
    }
}
