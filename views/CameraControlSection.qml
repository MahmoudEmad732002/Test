import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Rectangle {
    height: 120
    color: root.backgroundColor
    border.color: root.borderColor
    border.width: 1
    radius: 8

    Column {
        anchors.fill: parent
        anchors.margins: 15
        spacing: 15

        Text {
            text: "CAMERA CONTROLS"
            font.pixelSize: 14
            font.bold: true
            anchors.horizontalCenter: parent.horizontalCenter
            color: root.textColor
        }

        // Zoom Control
        RowLayout {
            width: parent.width
            spacing: 15

            Text {
                text: "Zoom Level:"
                font.pixelSize: 12
                font.bold: true
                color: root.textColor
            }

            SpinBox {
                id: zoomSpinBox
                from: 0
                to: 255
                value: viewModel.zoomLevel
                enabled: viewModel.connected

                background: Rectangle {
                    color: root.surfaceColor
                    border.color: root.borderColor
                    border.width: 1
                    radius: 3
                    implicitWidth: 80
                    implicitHeight: 30
                }

                contentItem: TextInput {
                    text: parent.textFromValue(parent.value, parent.locale)
                    color: root.textColor
                    horizontalAlignment: Qt.AlignHCenter
                    verticalAlignment: Qt.AlignVCenter
                }

                onValueChanged: viewModel.zoomLevel = value
            }

            Button {
                text: "Send Zoom"
                enabled: viewModel.connected

                background: Rectangle {
                    color: root.primaryColor
                    radius: 5
                    border.color: root.borderColor
                }

                contentItem: Text {
                    text: parent.text
                    color: "white"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.bold: true
                }

                onClicked: viewModel.sendZoom()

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
