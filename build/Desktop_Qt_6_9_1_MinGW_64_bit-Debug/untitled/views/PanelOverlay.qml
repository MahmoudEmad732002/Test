import QtQuick 2.15

// Semi-transparent overlay when any panel is visible
Rectangle {
    anchors.fill: parent
    color: "#000000"
    opacity: (root.controlsPanelVisible || root.telemetryPanelVisible || root.testPanelVisible ||
             root.capturePanelVisible || root.mapPanelVisible || root.visualizationPanelVisible) ? 0.3 : 0
    z: 999
    visible: root.controlsPanelVisible || root.telemetryPanelVisible || root.testPanelVisible ||
             root.capturePanelVisible || root.mapPanelVisible || root.visualizationPanelVisible

    Behavior on opacity {
        NumberAnimation {
            duration: 300
        }
    }

    MouseArea {
        anchors.fill: parent
        onClicked: {
            root.controlsPanelVisible = false
            root.telemetryPanelVisible = false
            root.testPanelVisible = false
            root.capturePanelVisible = false
            root.mapPanelVisible = false
            root.visualizationPanelVisible = false
        }
    }
}
