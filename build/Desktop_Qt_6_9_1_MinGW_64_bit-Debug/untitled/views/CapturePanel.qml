import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

// Capture Panel (Floating popup)
Rectangle {
    id: capturePanelRect
    width: 300
    height: 250
    x: root.capturePanelVisible ? (root.width - width) / 2 : root.width
    y: root.capturePanelVisible ? (root.height - height) / 2 : -height
    z: 1003
    color: root.surfaceColor
    border.color: root.borderColor
    border.width: 2
    radius: 15
    opacity: 0.98
    visible: root.capturePanelVisible

    Behavior on x {
        NumberAnimation {
            duration: 300
            easing.type: Easing.OutCubic
        }
    }

    Behavior on y {
        NumberAnimation {
            duration: 300
            easing.type: Easing.OutCubic
        }
    }

    // Panel header
    PanelHeader {
        id: captureHeader
        width: parent.width
        headerText: "CAPTURE OPTIONS"
        onCloseClicked: root.capturePanelVisible = false
    }

    // Panel content
    Column {
        anchors.top: captureHeader.bottom
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.margins: 20
        spacing: 20

        // Recording Section
        Rectangle {
            width: parent.width
            height: 80
            color: root.backgroundColor
            border.color: root.borderColor
            radius: 8

            Column {
                anchors.centerIn: parent
                spacing: 10

                Button {
                    text: mediaViewModel.isRecording ? "Stop Recording" : "Start Recording"
                    width: 200
                    height: 40
                    anchors.horizontalCenter: parent.horizontalCenter

                    background: Rectangle {
                        color: mediaViewModel.isRecording ? root.errorColor : "green"
                        radius: 8
                        border.color: root.borderColor
                        border.width: 1
                    }

                    contentItem: Text {
                        text: parent.text
                        color: root.textColor
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                    }

                    onClicked: {
                        root.capturePanelVisible = false
                        mediaViewModel.startOrStopRecording("")
                    }

                    MouseArea {
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        acceptedButtons: Qt.NoButton
                    }
                    hoverEnabled: false
                }
            }
        }

        // Screenshot Section
        Rectangle {
            width: parent.width
            height: 60
            color: root.backgroundColor
            border.color: root.borderColor
            radius: 8

            Button {
                text: "Take Screenshot"
                width: 200
                height: 40
                anchors.centerIn: parent

                background: Rectangle {
                    color: "green"
                    radius: 8
                    border.color: root.borderColor
                    border.width: 1
                }

                contentItem: Text {
                    text: parent.text
                    color: "white"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.bold: true
                }

                onClicked: {
                    root.capturePanelVisible = false
                    root.triggerScreenshot()
                }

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
