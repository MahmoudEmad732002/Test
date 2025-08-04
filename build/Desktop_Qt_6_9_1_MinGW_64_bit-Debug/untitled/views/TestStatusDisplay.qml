import QtQuick 2.15

Rectangle {
    height: 80
    color: root.backgroundColor
    border.color: root.successColor
    radius: 5

    Column {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 5

        Text {
            text: "Status: " + testViewModel.testStatus
            font.pixelSize: 12
            wrapMode: Text.WordWrap
            width: parent.width
            color: root.textColor
        }

        Text {
            text: "Frames Sent: " + testViewModel.framesSent
            font.pixelSize: 12
            font.bold: true
            color: root.successColor
        }
    }
}
