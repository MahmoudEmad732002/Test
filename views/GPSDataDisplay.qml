import QtQuick 2.15

Rectangle {
    height: 150
    color: root.backgroundColor
    border.color: mapViewModel.hasGPSData ? root.successColor : root.warningColor
    border.width: 2
    radius: 8

    Column {
        anchors.fill: parent
        anchors.margins: 15
        spacing: 12

        Text {
            text: mapViewModel.hasGPSData ? "GPS DATA" : "RANDOM MODE"
            font.pixelSize: 14
            font.bold: true
            color: mapViewModel.hasGPSData ? root.successColor : root.warningColor
            anchors.horizontalCenter: parent.horizontalCenter
        }

        // Latitude
        GPSDataRow {
            width: parent.width
            label: "Latitude:"
            value: mapViewModel.latitudeText
            hasGPS: mapViewModel.hasGPSData
        }

        // Longitude
        GPSDataRow {
            width: parent.width
            label: "Longitude:"
            value: mapViewModel.longitudeText
            hasGPS: mapViewModel.hasGPSData
        }

        // Altitude
        GPSDataRow {
            width: parent.width
            label: "Altitude:"
            value: mapViewModel.altitudeText
            hasGPS: mapViewModel.hasGPSData
        }
    }
}
