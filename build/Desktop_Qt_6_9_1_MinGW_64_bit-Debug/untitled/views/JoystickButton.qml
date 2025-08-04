import QtQuick 2.15
import QtQuick.Controls 2.15

Button {
    width: 50
    height: 40
    enabled: viewModel.connected

    background: Rectangle {
        color: parent.pressed ? Qt.darker(root.primaryColor, 1.2) : (parent.hovered ? Qt.lighter(root.primaryColor, 1.1) : root.primaryColor)
        border.color: parent.pressed ? Qt.lighter(root.borderColor, 1.5) : root.borderColor
        border.width: 2
        radius: 8

        // Add subtle shadow effect
        Rectangle {
            anchors.fill: parent
            anchors.topMargin: 2
            color: "transparent"
            border.color: Qt.rgba(255, 255, 255, 0.1)
            border.width: 1
            radius: parent.radius
        }
    }

    contentItem: Text {
        text: parent.text
        color: root.textColor
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        font.bold: true
    }

    MouseArea {
        anchors.fill: parent
        cursorShape: Qt.PointingHandCursor
        acceptedButtons: Qt.NoButton
    }
    hoverEnabled: false
}
