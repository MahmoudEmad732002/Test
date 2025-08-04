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
            text: "Port:"
            font.pixelSize: 12
            font.bold: true
            color: root.textColor
        }

        ComboBox {
            id: portComboBox
            Layout.preferredWidth: 120
            model: viewModel.availablePorts
            enabled: !viewModel.connected

            background: Rectangle {
                color: root.surfaceColor
                border.color: root.borderColor
                border.width: 1
                radius: 3
            }

            contentItem: Text {
                text: portComboBox.displayText
                color: root.textColor
                verticalAlignment: Text.AlignVCenter
                leftPadding: 8
            }
        }

        Text {
            text: "Baud Rate:"
            font.pixelSize: 12
            font.bold: true
            color: root.textColor
        }

        ComboBox {
            id: baudRateComboBox
            Layout.preferredWidth: 100
            model: viewModel.baudRates
            currentIndex: 4
            enabled: !viewModel.connected

            background: Rectangle {
                color: root.surfaceColor
                border.color: root.borderColor
                border.width: 1
                radius: 3
            }

            contentItem: Text {
                text: baudRateComboBox.displayText
                color: root.textColor
                verticalAlignment: Text.AlignVCenter
                leftPadding: 8
            }
        }

        Button {
            id: connectButton
            text: viewModel.connectButtonText
            Layout.preferredWidth: 100

            background: Rectangle {
                color: viewModel.connected ? "red" : "green"
                radius: 5
                border.color: root.borderColor
                border.width: 1
            }

            contentItem: Text {
                text: connectButton.text
                color: root.textColor
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                font.bold: true
            }

            onClicked: {
                if (portComboBox.currentText && baudRateComboBox.currentText) {
                    viewModel.connectToSerial(
                        portComboBox.currentText,
                        parseInt(baudRateComboBox.currentText)
                    )
                }
            }

            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                acceptedButtons: Qt.NoButton
            }
            hoverEnabled: false
        }

        // Control buttons
        TopBarButton {
            buttonText: "Visualization"
            width: 100
            onButtonClicked: root.visualizationPanelVisible = !root.visualizationPanelVisible
        }

        TopBarButton {
            buttonText: "Test"
            width: 60
            onButtonClicked: root.testPanelVisible = !root.testPanelVisible
        }

        TopBarButton {
            buttonText: "Controls"
            width: 80
            enabled: viewModel.connected
            backgroundColor: viewModel.connected ? root.primaryColor : "#353638"
            onButtonClicked: root.controlsPanelVisible = !root.controlsPanelVisible
        }

        TopBarButton {
            buttonText: "Map"
            width: 60
            onButtonClicked: root.mapPanelVisible = !root.mapPanelVisible
        }

        TopBarButton {
            buttonText: "Capture"
            width: 80
            onButtonClicked: root.capturePanelVisible = !root.capturePanelVisible
        }

        Item {
            Layout.fillWidth: true
        }

        Text {
            text: viewModel.statusMessage
            font.pixelSize: 11
            color: viewModel.connected ? root.successColor : root.errorColor
        }
    }
}
