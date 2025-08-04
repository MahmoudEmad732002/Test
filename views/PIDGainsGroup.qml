import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Rectangle {
    property string title: ""
    property int kpValue: 0
    property int kiValue: 0
    property int kdValue: 0

    signal kpChanged(int value)
    signal kiChanged(int value)
    signal kdChanged(int value)

    height: 90
    color: root.surfaceColor
    border.color: root.borderColor
    radius: 5

    Column {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 8

        Text {
            text: title
            font.pixelSize: 12
            font.bold: true
            color: root.textColor
        }

        RowLayout {
            width: parent.width
            spacing: 10

            Column {
                Text {
                    text: "Kp:"
                    font.pixelSize: 10
                    color: root.textColor
                }
                PIDSpinBox {
                    value: kpValue
                    onValueChanged: kpChanged(value)
                }
            }

            Column {
                Text {
                    text: "Ki:"
                    font.pixelSize: 10
                    color: root.textColor
                }
                PIDSpinBox {
                    value: kiValue
                    onValueChanged: kiChanged(value)
                }
            }

            Column {
                Text {
                    text: "Kd:"
                    font.pixelSize: 10
                    color: root.textColor
                }
                PIDSpinBox {
                    value: kdValue
                    onValueChanged: kdChanged(value)
                }
            }
        }
    }
}
