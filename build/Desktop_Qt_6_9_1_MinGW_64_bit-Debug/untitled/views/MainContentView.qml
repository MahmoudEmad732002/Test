import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

ScrollView {
    anchors.fill: parent

    Column {
        width: root.width - 40
        spacing: 15

        // Top bar with connection controls
        TopControlBar {
            id: topBar
            width: parent.width
        }

        // Camera control bar
        CameraControlBar {
            id: cameraBar
            width: parent.width
        }

        // Main content area with camera stream
        CameraDisplayArea {
            id: cameraDisplay
            width: parent.width
            height: 600
        }
    }
}
