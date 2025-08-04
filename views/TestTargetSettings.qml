import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Rectangle {
    height: 120
    color: root.backgroundColor
    border.color: root.borderColor
    radius: 5

    Column {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 10

        Text {
            text: "Target Settings"
            font.pixelSize: 14
            font.bold: true
            color: root.textColor
        }

        RowLayout {
            width: parent.width
            spacing: 10

            Text {
                text: "IP:"
                font.pixelSize: 12
                color: root.textColor
            }

            TextField {
                Layout.fillWidth: true
                text: testViewModel.targetIP
                enabled: !testViewModel.sending
                color: root.textColor

                background: Rectangle {
                    color: root.surfaceColor
                    border.color: root.borderColor
                    border.width: 1
                    radius: 3
                }

                onTextChanged: testViewModel.targetIP = text
            }
        }

        RowLayout {
            width: parent.width
            spacing: 10

            Text {
                text: "Port:"
                font.pixelSize: 12
                color: root.textColor
            }

            SpinBox {
                from: 1
                to: 65535
                value: testViewModel.targetPort
                enabled: !testViewModel.sending
                Layout.preferredWidth: 90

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

                onValueChanged: testViewModel.targetPort = value
            }

            Text {
                text: "FPS:"
                font.pixelSize: 12
                color: root.textColor
            }

            SpinBox {
                from: 1
                to: 60
                value: testViewModel.fps
                enabled: !testViewModel.sending
                Layout.preferredWidth: 90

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

                onValueChanged: testViewModel.fps = value
            }
        }
    }
}
