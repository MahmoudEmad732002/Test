#include "cameratestviewmodel.h"
#include <QDebug>

CameraTestViewModel::CameraTestViewModel(QObject *parent)
    : QObject(parent)
    , m_testModel(new CameraTestModel(this))
    , m_thermalTestModel(new CameraTestModel(this))
    , m_targetIP("127.0.0.1")
    , m_targetPort(5000)
    , m_fps(10)
    , m_sending(false)
    , m_framesSent(0)
    , m_testStatus("Ready to send test frames")
    , m_thermalTargetIP("127.0.0.1")
    , m_thermalTargetPort(5001)
    , m_thermalFps(10)
    , m_thermalSending(false)
    , m_thermalFramesSent(0)
    , m_thermalTestStatus("Ready to send thermal test frames")
    , m_frameWidth(640)
    , m_frameHeight(480)
    , m_quality(85)
{
    // Connect to regular camera test model signals
    connect(m_testModel, &CameraTestModel::sendingStatusChanged,
            this, &CameraTestViewModel::onSendingStatusChanged);
    connect(m_testModel, &CameraTestModel::framesSentChanged,
            this, &CameraTestViewModel::onFramesSentChanged);
    connect(m_testModel, &CameraTestModel::errorOccurred,
            this, &CameraTestViewModel::onTestError);
    connect(m_testModel, &CameraTestModel::statusMessageChanged,
            this, &CameraTestViewModel::onStatusMessageChanged);

    // Connect to thermal camera test model signals
    connect(m_thermalTestModel, &CameraTestModel::sendingStatusChanged,
            this, &CameraTestViewModel::onThermalSendingStatusChanged);
    connect(m_thermalTestModel, &CameraTestModel::framesSentChanged,
            this, &CameraTestViewModel::onThermalFramesSentChanged);
    connect(m_thermalTestModel, &CameraTestModel::errorOccurred,
            this, &CameraTestViewModel::onThermalTestError);
    connect(m_thermalTestModel, &CameraTestModel::statusMessageChanged,
            this, &CameraTestViewModel::onThermalStatusMessageChanged);
}

CameraTestViewModel::~CameraTestViewModel()
{
    if (m_sending) {
        stopSending();
    }
    if (m_thermalSending) {
        stopThermalSending();
    }
}

// Regular Camera Methods
void CameraTestViewModel::setTargetIP(const QString &ip)
{
    if (m_targetIP != ip) {
        m_targetIP = ip;
        emit targetIPChanged();
    }
}

void CameraTestViewModel::setTargetPort(int port)
{
    if (m_targetPort != port) {
        m_targetPort = port;
        emit targetPortChanged();
    }
}

void CameraTestViewModel::setFps(int fps)
{
    if (m_fps != fps) {
        m_fps = qBound(1, fps, 60);
        emit fpsChanged();
    }
}

void CameraTestViewModel::toggleSending()
{
    if (m_sending) {
        stopSending();
    } else {
        startSending();
    }
}

void CameraTestViewModel::startSending()
{
    if (!m_sending) {
        m_testModel->startSending(m_targetIP, m_targetPort, m_fps);
    }
}

void CameraTestViewModel::stopSending()
{
    if (m_sending) {
        m_testModel->stopSending();
    }
}

// Thermal Camera Methods
void CameraTestViewModel::setThermalTargetIP(const QString &ip)
{
    if (m_thermalTargetIP != ip) {
        m_thermalTargetIP = ip;
        emit thermalTargetIPChanged();
    }
}

void CameraTestViewModel::setThermalTargetPort(int port)
{
    if (m_thermalTargetPort != port) {
        m_thermalTargetPort = port;
        emit thermalTargetPortChanged();
    }
}

void CameraTestViewModel::setThermalFps(int fps)
{
    if (m_thermalFps != fps) {
        m_thermalFps = qBound(1, fps, 60);
        emit thermalFpsChanged();
    }
}

void CameraTestViewModel::toggleThermalSending()
{
    if (m_thermalSending) {
        stopThermalSending();
    } else {
        startThermalSending();
    }
}

void CameraTestViewModel::startThermalSending()
{
    if (!m_thermalSending) {
        m_thermalTestModel->startSending(m_thermalTargetIP, m_thermalTargetPort, m_thermalFps);
    }
}

void CameraTestViewModel::stopThermalSending()
{
    if (m_thermalSending) {
        m_thermalTestModel->stopSending();
    }
}

// Shared Frame Settings Methods
void CameraTestViewModel::setFrameWidth(int width)
{
    if (m_frameWidth != width) {
        m_frameWidth = qBound(320, width, 1920);
        m_testModel->setFrameSize(m_frameWidth, m_frameHeight);
        m_thermalTestModel->setFrameSize(m_frameWidth, m_frameHeight);
        emit frameSizeChanged();
    }
}

void CameraTestViewModel::setFrameHeight(int height)
{
    if (m_frameHeight != height) {
        m_frameHeight = qBound(240, height, 1080);
        m_testModel->setFrameSize(m_frameWidth, m_frameHeight);
        m_thermalTestModel->setFrameSize(m_frameWidth, m_frameHeight);
        emit frameSizeChanged();
    }
}

void CameraTestViewModel::setQuality(int quality)
{
    if (m_quality != quality) {
        m_quality = qBound(1, quality, 100);
        m_testModel->setQuality(m_quality);
        m_thermalTestModel->setQuality(m_quality);
        emit qualityChanged();
    }
}

// Regular Camera Slots
void CameraTestViewModel::onSendingStatusChanged(bool sending)
{
    if (m_sending != sending) {
        m_sending = sending;
        emit sendingChanged();
    }
}

void CameraTestViewModel::onFramesSentChanged(int count)
{
    if (m_framesSent != count) {
        m_framesSent = count;
        emit framesSentChanged();
    }
}

void CameraTestViewModel::onTestError(const QString &error)
{
    m_testStatus = "Error: " + error;
    emit testStatusChanged();
    qDebug() << "Camera test error:" << error;
}

void CameraTestViewModel::onStatusMessageChanged(const QString &message)
{
    if (m_testStatus != message) {
        m_testStatus = message;
        emit testStatusChanged();
    }
}

// Thermal Camera Slots
void CameraTestViewModel::onThermalSendingStatusChanged(bool sending)
{
    if (m_thermalSending != sending) {
        m_thermalSending = sending;
        emit thermalSendingChanged();
    }
}

void CameraTestViewModel::onThermalFramesSentChanged(int count)
{
    if (m_thermalFramesSent != count) {
        m_thermalFramesSent = count;
        emit thermalFramesSentChanged();
    }
}

void CameraTestViewModel::onThermalTestError(const QString &error)
{
    m_thermalTestStatus = "Thermal Error: " + error;
    emit thermalTestStatusChanged();
    qDebug() << "Thermal camera test error:" << error;
}

void CameraTestViewModel::onThermalStatusMessageChanged(const QString &message)
{
    if (m_thermalTestStatus != message) {
        m_thermalTestStatus = message;
        emit thermalTestStatusChanged();
    }
}
