import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

// Test Panel (Top-right floating)
Rectangle {
    id: testPanelRect
    width: 350
    height: parent.height
    x: root.testPanelVisible ? root.width - width - 20 : root.width
    y: 20
    z: 1002
    color: root.surfaceColor
    border.color: root.borderColor
    border.width: 2
    radius: 10
    opacity: 0.95
    visible: root.testPanelVisible

    Behavior on x {
        NumberAnimation {
            duration: 300
            easing.type: Easing.OutCubic
        }
    }

    // Panel header
    PanelHeader {
        id: testHeader
        width: parent.width
        headerText: "MJPEG TEST SENDER"
        onCloseClicked: root.testPanelVisible = false
    }

    // Panel content
    ScrollView {
        anchors.top: testHeader.bottom
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.margins: 15

        Column {
            width: testPanelRect.width - 30
            spacing: 15

            // Target settings
            TestTargetSettings {
                width: parent.width
            }

            // Frame settings
            TestFrameSettings {
                width: parent.width
            }

            // Control button
            Button {
                text: testViewModel.sendButtonText
                width: parent.width
                height: 40

                background: Rectangle {
                    color: testViewModel.sending ? root.errorColor : "green"
                    radius: 5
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
                    testViewModel.toggleSending()
                }

                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    acceptedButtons: Qt.NoButton
                }
                hoverEnabled: false
            }

            // Status display
            TestStatusDisplay {
                width: parent.width
            }
        }
    }
}
