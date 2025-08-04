import QtQuick 2.15
import QtQuick.Layouts 1.15

Item {
    property string label: ""
    property string value: ""
    property int fontSize: 13

    Layout.fillWidth: true
    height: 30

    Text {
        text: label
        font.pixelSize: fontSize
        font.bold: true
        color: root.textColor
    }

    Rectangle {
        Layout.fillWidth: true
        width: parent.width
        height: 30
        color: root.backgroundColor
        border.color: root.primaryColor
        radius: 5

        Text {
            anchors.centerIn: parent
            text: value
            font.pixelSize: fontSize
            color: root.successColor
            font.bold: true
        }
    }
}
