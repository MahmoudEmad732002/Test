import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

// Floating Controls Side Panel (Right)
Rectangle {
    id: controlsPanelRect
    width: 400
    height: root.height - 40
    x: root.controlsPanelVisible ? root.width - width - 20 : root.width
    y: 20
    z: 1000
    color: root.surfaceColor
    border.color: root.borderColor
    border.width: 2
    radius: 10
    opacity: 0.95
    visible: root.controlsPanelVisible

    Behavior on x {
        NumberAnimation {
            duration: 300
            easing.type: Easing.OutCubic
        }
    }

    // Panel header
    PanelHeader {
        id: panelHeader
        width: parent.width
        headerText: "CONTROLS PANEL"
        onCloseClicked: root.controlsPanelVisible = false
    }

    // Panel content
    ScrollView {
        anchors.top: panelHeader.bottom
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.margins: 15

        Column {
            width: controlsPanelRect.width - 30
            spacing: 20

            // Joystick Control Section
            JoystickControlSection {
                width: parent.width
            }

            // PID Gains Control Section
            PIDGainsControlSection {
                width: parent.width
            }

            // Camera Control Section
            CameraControlSection {
                width: parent.width
            }
        }
    }
}
