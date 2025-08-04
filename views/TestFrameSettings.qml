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
            text: "Frame Settings"
            font.pixelSize: 14
            font.bold: true
            color: root.textColor
        }

        RowLayout {
            width: parent.width
            spacing: 10

            Text {
                text: "Width:"
                font.pixelSize: 12
                color: root.textColor
            }

            SpinBox {
                from: 320
                to: 1920
                value: testViewModel.frameWidth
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

                onValueChanged: testViewModel.frameWidth = value
            }

            Text {
                text: "Height:"
                font.pixelSize: 12
                color: root.textColor
            }

            SpinBox {
                from: 240
                to: 1080
                value: testViewModel.frameHeight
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

                onValueChanged: testViewModel.frameHeight = value
            }
        }

        RowLayout {
            width: parent.width
            spacing: 10

            Text {
                text: "Quality:"
                font.pixelSize: 12
                color: root.textColor
            }

            SpinBox {
                from: 1
                to: 100
                value: testViewModel.quality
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

                onValueChanged: testViewModel.quality = value
            }

            Text {
                text: "%"
                font.pixelSize: 12
                color: root.textColor
            }
        }
    }
}
