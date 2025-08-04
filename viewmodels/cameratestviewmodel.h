#ifndef CAMERATESTVIEWMODEL_H
#define CAMERATESTVIEWMODEL_H

#include <QObject>
#include "models/CameraTestModel.h"

class CameraTestViewModel : public QObject
{
    Q_OBJECT

    // Regular camera test sender properties
    Q_PROPERTY(QString targetIP READ targetIP WRITE setTargetIP NOTIFY targetIPChanged)
    Q_PROPERTY(int targetPort READ targetPort WRITE setTargetPort NOTIFY targetPortChanged)
    Q_PROPERTY(int fps READ fps WRITE setFps NOTIFY fpsChanged)
    Q_PROPERTY(bool sending READ sending NOTIFY sendingChanged)
    Q_PROPERTY(QString sendButtonText READ sendButtonText NOTIFY sendingChanged)
    Q_PROPERTY(QString sendButtonColor READ sendButtonColor NOTIFY sendingChanged)
    Q_PROPERTY(int framesSent READ framesSent NOTIFY framesSentChanged)
    Q_PROPERTY(QString testStatus READ testStatus NOTIFY testStatusChanged)

    // Thermal camera test sender properties
    Q_PROPERTY(QString thermalTargetIP READ thermalTargetIP WRITE setThermalTargetIP NOTIFY thermalTargetIPChanged)
    Q_PROPERTY(int thermalTargetPort READ thermalTargetPort WRITE setThermalTargetPort NOTIFY thermalTargetPortChanged)
    Q_PROPERTY(int thermalFps READ thermalFps WRITE setThermalFps NOTIFY thermalFpsChanged)
    Q_PROPERTY(bool thermalSending READ thermalSending NOTIFY thermalSendingChanged)
    Q_PROPERTY(QString thermalSendButtonText READ thermalSendButtonText NOTIFY thermalSendingChanged)
    Q_PROPERTY(QString thermalSendButtonColor READ thermalSendButtonColor NOTIFY thermalSendingChanged)
    Q_PROPERTY(int thermalFramesSent READ thermalFramesSent NOTIFY thermalFramesSentChanged)
    Q_PROPERTY(QString thermalTestStatus READ thermalTestStatus NOTIFY thermalTestStatusChanged)

    // Frame settings (shared between both cameras)
    Q_PROPERTY(int frameWidth READ frameWidth WRITE setFrameWidth NOTIFY frameSizeChanged)
    Q_PROPERTY(int frameHeight READ frameHeight WRITE setFrameHeight NOTIFY frameSizeChanged)
    Q_PROPERTY(int quality READ quality WRITE setQuality NOTIFY qualityChanged)

public:
    explicit CameraTestViewModel(QObject *parent = nullptr);
    ~CameraTestViewModel();

    // Regular camera property getters
    QString targetIP() const { return m_targetIP; }
    int targetPort() const { return m_targetPort; }
    int fps() const { return m_fps; }
    bool sending() const { return m_sending; }
    QString sendButtonText() const { return m_sending ? "Stop Sending" : "Start Sending"; }
    QString sendButtonColor() const { return m_sending ? "#FF4444" : "#44AA44"; }
    int framesSent() const { return m_framesSent; }
    QString testStatus() const { return m_testStatus; }

    // Thermal camera property getters
    QString thermalTargetIP() const { return m_thermalTargetIP; }
    int thermalTargetPort() const { return m_thermalTargetPort; }
    int thermalFps() const { return m_thermalFps; }
    bool thermalSending() const { return m_thermalSending; }
    QString thermalSendButtonText() const { return m_thermalSending ? "Stop Thermal" : "Start Thermal"; }
    QString thermalSendButtonColor() const { return m_thermalSending ? "#FF4444" : "#44AA44"; }
    int thermalFramesSent() const { return m_thermalFramesSent; }
    QString thermalTestStatus() const { return m_thermalTestStatus; }

    // Shared frame settings getters
    int frameWidth() const { return m_frameWidth; }
    int frameHeight() const { return m_frameHeight; }
    int quality() const { return m_quality; }

    // Regular camera property setters
    void setTargetIP(const QString &ip);
    void setTargetPort(int port);
    void setFps(int fps);

    // Thermal camera property setters
    void setThermalTargetIP(const QString &ip);
    void setThermalTargetPort(int port);
    void setThermalFps(int fps);

    // Shared frame settings setters
    void setFrameWidth(int width);
    void setFrameHeight(int height);
    void setQuality(int quality);

    // QML-callable methods for regular camera
    Q_INVOKABLE void toggleSending();
    Q_INVOKABLE void startSending();
    Q_INVOKABLE void stopSending();

    // QML-callable methods for thermal camera
    Q_INVOKABLE void toggleThermalSending();
    Q_INVOKABLE void startThermalSending();
    Q_INVOKABLE void stopThermalSending();

signals:
    // Regular camera signals
    void targetIPChanged();
    void targetPortChanged();
    void fpsChanged();
    void sendingChanged();
    void framesSentChanged();
    void testStatusChanged();

    // Thermal camera signals
    void thermalTargetIPChanged();
    void thermalTargetPortChanged();
    void thermalFpsChanged();
    void thermalSendingChanged();
    void thermalFramesSentChanged();
    void thermalTestStatusChanged();

    // Shared frame settings signals
    void frameSizeChanged();
    void qualityChanged();

private slots:
    // Regular camera slots
    void onSendingStatusChanged(bool sending);
    void onFramesSentChanged(int count);
    void onTestError(const QString &error);
    void onStatusMessageChanged(const QString &message);

    // Thermal camera slots
    void onThermalSendingStatusChanged(bool sending);
    void onThermalFramesSentChanged(int count);
    void onThermalTestError(const QString &error);
    void onThermalStatusMessageChanged(const QString &message);

private:
    // Regular camera test model
    CameraTestModel *m_testModel;

    // Thermal camera test model
    CameraTestModel *m_thermalTestModel;

    // Regular camera properties
    QString m_targetIP;
    int m_targetPort;
    int m_fps;
    bool m_sending;
    int m_framesSent;
    QString m_testStatus;

    // Thermal camera properties
    QString m_thermalTargetIP;
    int m_thermalTargetPort;
    int m_thermalFps;
    bool m_thermalSending;
    int m_thermalFramesSent;
    QString m_thermalTestStatus;

    // Shared frame settings
    int m_frameWidth;
    int m_frameHeight;
    int m_quality;
};

#endif // CAMERATESTVIEWMODEL_H
