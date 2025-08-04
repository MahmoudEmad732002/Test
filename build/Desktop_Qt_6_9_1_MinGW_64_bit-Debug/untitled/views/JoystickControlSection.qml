import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Rectangle {
    height: 320
    color: root.backgroundColor
    border.color: root.borderColor
    border.width: 1
    radius: 8

    Column {
        anchors.fill: parent
        anchors.margins: 15
        spacing: 15

        Text {
            text: "JOYSTICK CONTROL"
            font.pixelSize: 14
            font.bold: true
            anchors.horizontalCenter: parent.horizontalCenter
            color: root.textColor
        }

        // Joystick visual representation and controls
        Item {
            width: parent.width
            height: 180

            // Up button
            JoystickButton {
                id: upButton
                text: "↑"
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.top: parent.top
                onClicked: viewModel.sendJoystickUp()
            }

            // Left and Right buttons
            RowLayout {
                anchors.centerIn: parent
                spacing: 60

                JoystickButton {
                    id: leftButton
                    text: "←"
                    Layout.preferredWidth: 50
                    Layout.preferredHeight: 40
                    onClicked: viewModel.sendJoystickLeft()
                }

                JoystickButton {
                    id: rightButton
                    text: "→"
                    Layout.preferredWidth: 50
                    Layout.preferredHeight: 40
                    onClicked: viewModel.sendJoystickRight()
                }
            }

            // Down button
            JoystickButton {
                id: downButton
                text: "↓"
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.bottom: parent.bottom
                onClicked: viewModel.sendJoystickDown()
            }
        }

        // Current values display
        RowLayout {
            width: parent.width
            spacing: 20

            Column {
                Text {
                    text: "Pitch Value:"
                    font.pixelSize: 11
                    font.bold: true
                    color: root.textColor
                }

                JoystickSpinBox {
                    value: viewModel.joystickPitch
                    onValueChanged: {
                        if (value !== viewModel.joystickPitch) {
                            viewModel.joystickPitch = value
                            viewModel.sendCurrentJoystickValues()
                        }
                    }
                }
            }

            Column {
                Text {
                    text: "Yaw Value:"
                    font.pixelSize: 11
                    font.bold: true
                    color: root.textColor
                }

                JoystickSpinBox {
                    value: viewModel.joystickYaw
                    onValueChanged: {
                        if (value !== viewModel.joystickYaw) {
                            viewModel.joystickYaw = value
                            viewModel.sendCurrentJoystickValues()
                        }
                    }
                }
            }
        }
    }
}
