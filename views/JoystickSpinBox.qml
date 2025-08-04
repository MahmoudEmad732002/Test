import QtQuick 2.15
import QtQuick.Controls 2.15
import  QtQuick.Layouts
SpinBox {
    from: 0
    to: 255
    enabled: viewModel.connected
    Layout.preferredWidth: 80

    background: Rectangle {
        implicitWidth: 80
        implicitHeight: 30
        color: root.surfaceColor
        border.color: root.borderColor
        border.width: 1
        radius: 3
    }

    contentItem: TextInput {
        anchors.fill: parent
        anchors.margins: 4
        text: parent.textFromValue(parent.value, parent.locale)
        color: root.textColor
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        font.pixelSize: 13
    }
}
