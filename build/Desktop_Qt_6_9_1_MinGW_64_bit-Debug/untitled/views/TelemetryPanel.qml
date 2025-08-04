import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Item {
    // Left Arrow Button for Telemetry Panel
    Button {
        id: telemetryArrowButton
        width: 40
        height: 40

        x: root.telemetryPanelVisible ? 330 : 20
        y: 200
        z: 1001
        text: root.telemetryPanelVisible ? "◀" : "▶"

        background: Rectangle {
            color: root.primaryColor
            radius: 20
            border.color: root.borderColor
            border.width: 2
        }

        contentItem: Text {
            text: telemetryArrowButton.text
            color: "white"
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            font.bold: true
        }

        Behavior on x {
            NumberAnimation {
                duration: 300
                easing.type: Easing.OutCubic
            }
        }

        onClicked: {
            root.telemetryPanelVisible = !root.telemetryPanelVisible
        }

        MouseArea {
            anchors.fill: parent
            cursorShape: Qt.PointingHandCursor
            acceptedButtons: Qt.NoButton
        }
        hoverEnabled: false
    }

    // Floating Telemetry Side Panel (Left)
    Rectangle {
        id: telemetryPanelRect
        width: 300
        height: root.height - 300
        x: root.telemetryPanelVisible ? 20 : -width
        y: 105
        z: 1000
        color: root.surfaceColor
        border.color: root.borderColor
        border.width: 2
        radius: 10
        opacity: 0.95
        visible: root.telemetryPanelVisible

        Behavior on x {
            NumberAnimation {
                duration: 300
                easing.type: Easing.OutCubic
            }
        }

        // Panel header
        PanelHeader {
            id: telemetryHeader
            width: parent.width
            headerText: "TELEMETRY DATA"
            onCloseClicked: root.telemetryPanelVisible = false
        }

        // Panel content
        ScrollView {
            anchors.top: telemetryHeader.bottom
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.margins: 15

            GridLayout {
                columns: 2
                columnSpacing: 20
                rowSpacing: 15
                width: telemetryPanelRect.width - 30

                // Roll
                TelemetryDataItem {
                    label: "Roll:"
                    value: viewModel.roll + "°"
                }

                // Pitch
                TelemetryDataItem {
                    label: "Pitch:"
                    value: viewModel.pitch + "°"
                }

                // Yaw
                TelemetryDataItem {
                    label: "Yaw:"
                    value: viewModel.yaw + "°"
                }

                // Azimuth Motor
                TelemetryDataItem {
                    label: "Azimuth Motor:"
                    value: viewModel.azimuthMotor.toString()
                }

                // Elevation Motor
                TelemetryDataItem {
                    label: "Elevation Motor:"
                    value: viewModel.elevationMotor.toString()
                }

                // Latitude
                TelemetryDataItem {
                    label: "Latitude:"
                    value: viewModel.latitude.toFixed(7) + "°"
                    fontSize: 11
                }

                // Longitude
                TelemetryDataItem {
                    label: "Longitude:"
                    value: viewModel.longitude.toFixed(7) + "°"
                    fontSize: 11
                }

                // Altitude
                TelemetryDataItem {
                    label: "Altitude:"
                    value: viewModel.altitude.toFixed(2) + " m"
                }
            }
        }
    }
}
