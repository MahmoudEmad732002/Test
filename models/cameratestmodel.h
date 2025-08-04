#ifndef CAMERATESTMODEL_H
#define CAMERATESTMODEL_H

#include <QObject>
#include <QTimer>
#include <QUdpSocket>
#include <QPainter>
#include <QPixmap>
#include <QBuffer>
#include <QDateTime>

class CameraTestModel : public QObject
{
    Q_OBJECT

public:
    explicit CameraTestModel(QObject *parent = nullptr);
    ~CameraTestModel();

    struct TestSettings {
        QString targetIP;
        int targetPort;
        int fps;
        int frameWidth;
        int frameHeight;
        int quality;
    };

public slots:
    void startSending(const QString &targetIP, int targetPort, int fps = 10);
    void stopSending();
    bool isSending() const;
    void setFrameSize(int width, int height);
    void setQuality(int quality);

signals:
    void sendingStatusChanged(bool sending);
    void framesSentChanged(int count);
    void errorOccurred(const QString &error);
    void statusMessageChanged(const QString &message);

private slots:
    void generateAndSendFrame();

private:
    QTimer *m_sendTimer;
    QUdpSocket *m_udpSocket;
    TestSettings m_settings;
    bool m_sending;
    int m_framesSent;
    QString m_statusMessage;

    // Optimized frame generation methods
    QByteArray createOptimizedTestFrame(int frameNumber);
    void sendFrameDataReliable(const QByteArray &frameData);
    QPixmap generateOptimizedFramePixmap(int frameNumber);

    // Legacy methods (for compatibility)
    QByteArray createTestFrame(int frameNumber);
    void sendFrameData(const QByteArray &frameData);
    QPixmap generateFramePixmap(int frameNumber);
};

#endif // CAMERATESTMODEL_H
