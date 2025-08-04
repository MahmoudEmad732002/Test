import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtLocation 5.15
import QtPositioning 5.15

// Real Map Panel with Google Maps style
Rectangle {
    id: mapPanelRect
    width: 400
    height: root.height - 40
    x: root.mapPanelVisible ? root.width - width - 20 : root.width
    y: 20
    z: 1000
    color: root.surfaceColor
    border.color: root.borderColor
    border.width: 2
    radius: 10
    opacity: 0.95
    visible: root.mapPanelVisible

    Behavior on x {
        NumberAnimation {
            duration: 300
            easing.type: Easing.OutCubic
        }
    }

    // Panel header
    PanelHeader {
        id: mapHeader
        width: parent.width
        headerText: "MAP VIEW"
        onCloseClicked: root.mapPanelVisible = false
    }

    // Panel content
    Column {
        anchors.top: mapHeader.bottom
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.margins: 15
        spacing: 15

        // Map View
        Rectangle {
            width: parent.width
            height: 450
            color: root.backgroundColor
            border.color: root.borderColor
            border.width: 2
            radius: 8
            clip: true

            Map {
                id: map
                anchors.fill: parent
                anchors.margins: 2

                // Map plugin - OpenStreetMap (free)
                plugin: Plugin {
                    name: "osm"
                }

                center: mapViewModel.mapCenter
                zoomLevel: 12

                // Plane marker
                MapQuickItem {
                    id: planeMarker
                    coordinate: mapViewModel.planeCoordinate
                    anchorPoint.x: planeIcon.width / 2
                    anchorPoint.y: planeIcon.height / 2

                    sourceItem: PlaneMarker {
                        id: planeIcon
                        rotation: mapViewModel.planeHeading
                        hasGPS: mapViewModel.hasGPSData
                    }
                }
            }
        }

        // GPS Data Display Rectangle
        GPSDataDisplay {
            width: parent.width
        }
    }
}
