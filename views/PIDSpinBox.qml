import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts
SpinBox {
    from: 0
    to: 255
    enabled: viewModel.connected
    Layout.preferredWidth: 80

    background: Rectangle {
        color: root.backgroundColor
        border.color: root.borderColor
        border.width: 1
        radius: 3
        implicitWidth: 80
        implicitHeight: 30
    }

    contentItem: TextInput {
        text: parent.textFromValue(parent.value, parent.locale)
        color: root.textColor
        horizontalAlignment: Qt.AlignHCenter
        verticalAlignment: Qt.AlignVCenter
    }
}
