import QtQuick 2.15
import QtQuick.Controls 2.15

Button {
    property string buttonText: ""
    property string backgroundColor: root.primaryColor

    signal buttonClicked()

    text: buttonText

    background: Rectangle {
        color: backgroundColor
        radius: 5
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

    onClicked: buttonClicked()

    MouseArea {
        anchors.fill: parent
        cursorShape: Qt.PointingHandCursor
        acceptedButtons: Qt.NoButton
    }
    hoverEnabled: false
}
