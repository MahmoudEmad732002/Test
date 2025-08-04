import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

// Floating Visualization Side Panel (Right)
Rectangle {
    id: visualizationPanelRect
    width: 450
    height: root.height - 40
    x: root.visualizationPanelVisible ? root.width - width - 20 : root.width
    y: 20
    z: 1000
    color: root.surfaceColor
    border.color: root.borderColor
    border.width: 2
    radius: 10
    opacity: 0.95
    visible: root.visualizationPanelVisible

    Behavior on x {
        NumberAnimation {
            duration: 300
            easing.type: Easing.OutCubic
        }
    }

    // Panel header
    PanelHeader {
        id: visualizationHeader
        width: parent.width
        headerText: "THERMAL VISUALIZATION"
        onCloseClicked: root.visualizationPanelVisible = false
    }

    // Panel content
    ScrollView {
        anchors.top: visualizationHeader.bottom
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.margins: 15

        Column {
            width: visualizationPanelRect.width - 30
            spacing: 20

            // Thermal Camera Controls
            ThermalCameraControls {
                width: parent.width
            }

            // Thermal Camera Display
            ThermalCameraDisplay {
                width: parent.width
            }

            // Thermal Analysis Tools
            ThermalAnalysisSection {
                width: parent.width
            }
        }
    }
}
