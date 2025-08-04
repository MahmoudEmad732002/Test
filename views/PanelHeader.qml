import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Rectangle {
    property string headerText: ""
    signal closeClicked()

    height: 50
    color: root.primaryColor
    border.color: root.borderColor
    radius: 10
    anchors.top: parent.top

    RowLayout {
        anchors.fill: parent
        anchors.margins: 10

        Text {
            text: headerText
            font.pixelSize: 16
            font.bold: true
            Layout.fillWidth: true
            color: root.textColor
        }

        Button {
            text: "✕"
            width: 30
            height: 30

            background: Rectangle {
                color: parent.pressed ? Qt.darker(root.errorColor, 1.2) : root.errorColor
                radius: 15
                border.color: root.borderColor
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

            onClicked: closeClicked()
        }
    }
}
