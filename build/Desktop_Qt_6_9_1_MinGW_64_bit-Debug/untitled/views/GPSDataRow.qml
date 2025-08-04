import QtQuick 2.15

Row {
    property string label: ""
    property string value: ""
    property bool hasGPS: false

    spacing: 10

    Text {
        text: label
        font.pixelSize: 12
        font.bold: true
        color: root.textColor
        width: 70
    }

    Text {
        text: value
        font.pixelSize: 12
        color: hasGPS ? root.successColor : root.warningColor
        font.bold: true
    }
}
