import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Rectangle {
    height: 300
    color: root.backgroundColor
    border.color: root.borderColor
    border.width: 1
    radius: 8

    Column {
        anchors.fill: parent
        anchors.margins: 15
        spacing: 10

        Text {
            text: "PID GAINS CONTROL"
            font.pixelSize: 14
            font.bold: true
            anchors.horizontalCenter: parent.horizontalCenter
            color: root.textColor
        }

        // Azimuth PID gains
        PIDGainsGroup {
            width: parent.width
            title: "Azimuth Motor PID"
            kpValue: viewModel.azimuthKp
            kiValue: viewModel.azimuthKi
            kdValue: viewModel.azimuthKd
            onKpChanged: viewModel.azimuthKp = value
            onKiChanged: viewModel.azimuthKi = value
            onKdChanged: viewModel.azimuthKd = value
        }

        // Elevation PID gains
        PIDGainsGroup {
            width: parent.width
            title: "Elevation Motor PID"
            kpValue: viewModel.elevationKp
            kiValue: viewModel.elevationKi
            kdValue: viewModel.elevationKd
            onKpChanged: viewModel.elevationKp = value
            onKiChanged: viewModel.elevationKi = value
            onKdChanged: viewModel.elevationKd = value
        }

        // Send PID gains button
        Button {
            text: "Send PID Gains"
            width: 150
            height: 35
            anchors.horizontalCenter: parent.horizontalCenter
            enabled: viewModel.connected

            background: Rectangle {
                color: root.primaryColor
                radius: 5
                border.color: root.borderColor
            }

            contentItem: Text {
                text: parent.text
                color: root.textColor
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                font.bold: true
            }

            onClicked: viewModel.sendPIDGains()

            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                acceptedButtons: Qt.NoButton
            }
            hoverEnabled: false
        }
    }
}
