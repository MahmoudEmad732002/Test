#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include "viewmodels/serialviewmodel.h"
#include "viewmodels/cameraviewmode.h"
#include"viewmodels/cameratestviewmodel.h"
#include "viewmodels/captureviewmodel.h" // Add this include
#include "viewmodels/mediamanagerviewmodel.h"
#include"viewmodels/mapviewmodel.h"
#include "viewmodels/thermalcameraviewmodel.h"

 int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    qmlRegisterType<SerialViewModel>("SerialApp", 1, 0, "SerialViewModel");
    qmlRegisterType<CameraViewModel>("SerialApp", 1, 0, "CameraViewModel");
    qmlRegisterType<CameraTestViewModel>("SerialApp", 1, 0, "CameraTestViewModel");
    qmlRegisterType<CaptureViewModel>("SerialApp", 1, 0, "CaptureViewModel"); // Add this line
    // In your main.cpp, add this line with other qmlRegisterType calls:
    qmlRegisterType<MediaManagerViewModel>("SerialApp", 1, 0, "MediaManagerViewModel");
    qmlRegisterType<MapViewModel>("SerialApp", 1, 0, "MapViewModel");
    qmlRegisterType<ThermalCameraViewModel>("SerialApp", 1, 0, "ThermalCameraViewModel");

     QQmlApplicationEngine engine;

    // Add these lines with the other qmlRegisterType calls:

    // Update the engine.addImageProvider line to include thermal provider:
    // Register both image providers
    engine.addImageProvider("camera", new CameraImageProvider());
     engine.addImageProvider("thermal", new ThermalImageProvider());

     QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    engine.loadFromModule("untitled", "Main");

    return app.exec();
}
