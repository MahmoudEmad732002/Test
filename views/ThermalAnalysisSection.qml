import QtQuick 2.15

Rectangle {
    height: 120
    color: root.backgroundColor
    border.color: root.borderColor
    border.width: 1
    radius: 8

    Column {
        anchors.fill: parent
        anchors.margins: 15
        spacing: 10

        Text {
            text: "THERMAL ANALYSIS"
            font.pixelSize: 14
            font.bold: true
            anchors.horizontalCenter: parent.horizontalCenter
            color: root.textColor
        }

        Text {
            text: "Temperature range, hotspot detection,\nand thermal analysis tools will be\navailable in future updates."
            font.pixelSize: 11
            color: "#888888"
            horizontalAlignment: Text.AlignHCenter
            anchors.horizontalCenter: parent.horizontalCenter
            lineHeight: 1.3
        }
    }
}
