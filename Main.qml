import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import SerialApp 1.0
import QtLocation 5.15
import QtPositioning 5.15
import "views"

ApplicationWindow {
    id: root
    visible: true
    width: 1200
    height: 900
    title: "Serial MVVM Application with Camera Test"
    color: backgroundColor

    // Theme Properties
    property string primaryColor: "#FF4713"
    property string backgroundColor: "#1a1a1a"
    property string surfaceColor: "#2d2d2d"
    property string borderColor: "#404040"
    property string textColor: "#ffffff"
    property string accentColor: "#FF6B35"
    property string successColor: "#4CAF50"
    property string warningColor: "#FFC107"
    property string errorColor: "#F44336"

    // Panel visibility properties
    property bool mapPanelVisible: false
    property bool controlsPanelVisible: false
    property bool telemetryPanelVisible: false
    property bool testPanelVisible: false
    property bool capturePanelVisible: false
    property bool visualizationPanelVisible: false

    // ViewModels
    SerialViewModel {
        id: viewModel
    }

    MediaManagerViewModel {
        id: mediaViewModel
        Component.onCompleted: {
            mediaViewModel.setWindow(root)
        }
    }

    ThermalCameraViewModel {
        id: thermalCameraViewModel
    }

    CameraViewModel {
        id: cameraViewModel
    }

    CameraTestViewModel {
        id: testViewModel
    }

    MapViewModel {
        id: mapViewModel
        Component.onCompleted: {
            viewModel.telemetryChanged.connect(function() {
                mapViewModel.updateGPSData(
                    viewModel.latitude,
                    viewModel.longitude,
                    viewModel.altitude
                );
            });
        }
    }

    // Main Content Area
    MainContentView {
        id: mainContent
        anchors.fill: parent
        anchors.margins: 10
    }

    // Side Panels
    TelemetryPanel {
        id: telemetryPanel
    }

    ControlsPanel {
        id: controlsPanel
    }

    TestPanel {
        id: testPanel
    }

    CapturePanel {
        id: capturePanel
    }

    MapPanel {
        id: mapPanel
    }

    VisualizationPanel {
        id: visualizationPanel
    }

    // Common Components
    PanelOverlay {
        id: panelOverlay
    }

    FlashEffect {
        id: flashEffect
    }

    // Timer for delayed screenshot
    Timer {
        id: screenshotTimer
        interval: 350
        repeat: false
        onTriggered: {
            flashEffect.startFlash()
            mediaViewModel.takeSnapshot("")
        }
    }

    // Function to trigger screenshot
    function triggerScreenshot() {
        screenshotTimer.start()
    }
}
