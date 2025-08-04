#include "cameratestmodel.h"
#include <QDebug>
#include <QHostAddress>
#include <QPen>
#include <QBrush>
#include <QFont>
#include <QThread>

CameraTestModel::CameraTestModel(QObject *parent)
    : QObject(parent)
    , m_sendTimer(new QTimer(this))
    , m_udpSocket(new QUdpSocket(this))
    , m_sending(false)
    , m_framesSent(0)
{
    // Default settings - smaller frames for better UDP transmission
    m_settings.targetIP = "127.0.0.1";
    m_settings.targetPort = 5000;
    m_settings.fps = 10;
    m_settings.frameWidth = 320;  // Reduced from 640
    m_settings.frameHeight = 240; // Reduced from 480
    m_settings.quality = 60;      // Reduced from 85

    // Connect timer
    connect(m_sendTimer, &QTimer::timeout, this, &CameraTestModel::generateAndSendFrame);

    m_statusMessage = "Ready to send test frames";
}

CameraTestModel::~CameraTestModel()
{
    stopSending();
}

void CameraTestModel::startSending(const QString &targetIP, int targetPort, int fps)
{
    if (m_sending) {
        stopSending();
    }

    m_settings.targetIP = targetIP;
    m_settings.targetPort = targetPort;
    m_settings.fps = fps;

    // Calculate timer interval with some jitter reduction
    int interval = qMax(50, 1000 / fps); // Minimum 50ms (20 FPS max)
    m_sendTimer->setInterval(interval);

    // Reset counters
    m_framesSent = 0;
    emit framesSentChanged(m_framesSent);

    // Start sending
    m_sendTimer->start();
    m_sending = true;

    m_statusMessage = QString("Sending to %1:%2 at %3 FPS")
                          .arg(targetIP)
                          .arg(targetPort)
                          .arg(fps);

    emit sendingStatusChanged(true);
    emit statusMessageChanged(m_statusMessage);

    qDebug() << "Started sending test frames to" << targetIP << ":" << targetPort << "at" << fps << "FPS";
    qDebug() << "Frame size:" << m_settings.frameWidth << "x" << m_settings.frameHeight << "quality:" << m_settings.quality;
}

void CameraTestModel::stopSending()
{
    if (!m_sending) {
        return;
    }

    m_sendTimer->stop();
    m_sending = false;

    m_statusMessage = QString("Stopped. Sent %1 frames").arg(m_framesSent);

    emit sendingStatusChanged(false);
    emit statusMessageChanged(m_statusMessage);

    qDebug() << "Stopped sending test frames. Total sent:" << m_framesSent;
}

bool CameraTestModel::isSending() const
{
    return m_sending;
}

void CameraTestModel::setFrameSize(int width, int height)
{
    // Limit frame size to reduce UDP packet fragmentation
    m_settings.frameWidth = width;
    m_settings.frameHeight = height;

    qDebug() << "Frame size changed to:" << m_settings.frameWidth << "x" << m_settings.frameHeight;
}

void CameraTestModel::setQuality(int quality)
{
    // Lower quality for better UDP transmission
    m_settings.quality = qBound(20, quality, 80);
    qDebug() << "Quality changed to:" << m_settings.quality;
}

void CameraTestModel::generateAndSendFrame()
{
    // Use a simpler, faster frame generation to reduce CPU load
    QByteArray frameData = createOptimizedTestFrame(m_framesSent + 1);

    if (!frameData.isEmpty()) {
        sendFrameDataReliable(frameData);
        m_framesSent++;
        emit framesSentChanged(m_framesSent);

        if (m_framesSent % 10 == 0) { // Update status every 10 frames
            m_statusMessage = QString("Sending frame %1 to %2:%3 (%4 KB)")
                                  .arg(m_framesSent)
                                  .arg(m_settings.targetIP)
                                  .arg(m_settings.targetPort)
                                  .arg(frameData.size() / 1024.0, 0, 'f', 1);
            emit statusMessageChanged(m_statusMessage);
        }

        // Debug every 30 frames
        if (m_framesSent % 30 == 0) {
            qDebug() << "Sent frame" << m_framesSent << "size:" << frameData.size() << "bytes"
                     << "packets:" << (frameData.size() + 1300) / 1300;
        }
    }
}

QByteArray CameraTestModel::createOptimizedTestFrame(int frameNumber)
{
    // Create a smaller, simpler frame to reduce processing time and packet loss
    QPixmap pixmap = generateOptimizedFramePixmap(frameNumber);

    // Convert to JPEG with optimized settings
    QBuffer buffer;
    buffer.open(QIODevice::WriteOnly);

    if (pixmap.save(&buffer, "JPEG", m_settings.quality)) {
        QByteArray data = buffer.data();

        // Verify JPEG markers
        if (data.startsWith(QByteArray::fromHex("FFD8")) && data.endsWith(QByteArray::fromHex("FFD9"))) {
            // Log frame size information
            if (m_framesSent % 30 == 0) {
                qDebug() << "Created JPEG frame" << frameNumber << "size:" << data.size() << "bytes"
                         << "will need" << (data.size() + 1300) / 1300 << "UDP packets";
            }
            return data;
        } else {
            qDebug() << "ERROR: Created frame missing JPEG markers!";
            emit errorOccurred("Invalid JPEG frame created");
            return QByteArray();
        }
    } else {
        emit errorOccurred("Failed to create JPEG frame");
        return QByteArray();
    }
}

QPixmap CameraTestModel::generateOptimizedFramePixmap(int frameNumber)
{
    QPixmap pixmap(m_settings.frameWidth, m_settings.frameHeight);

    // Use solid colors instead of gradients for smaller file size
    QColor bgColor = QColor::fromHsv((frameNumber * 2) % 360, 100, 180);
    pixmap.fill(bgColor);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, false); // Disable antialiasing for speed

    // Simplified drawing for better performance
    QFont titleFont("Arial", qMax(12, m_settings.frameWidth / 30), QFont::Bold);
    QFont infoFont("Arial", qMax(8, m_settings.frameWidth / 50));

    // Draw frame info with high contrast
    painter.setPen(QPen(Qt::white, 2));
    painter.setFont(titleFont);

    int textY = 30;
    painter.drawText(10, textY, QString("FRAME #%1").arg(frameNumber));

    // Draw simplified timestamp
    painter.setFont(infoFont);
    textY += 25;
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    painter.drawText(10, textY, QString("Time: %1").arg(timestamp));

    // Draw settings info
    textY += 20;
    painter.drawText(10, textY, QString("%1:%2 @%3fps").arg(m_settings.targetIP).arg(m_settings.targetPort).arg(m_settings.fps));
    textY += 15;
    painter.drawText(10, textY, QString("%1x%2 Q%3%").arg(m_settings.frameWidth).arg(m_settings.frameHeight).arg(m_settings.quality));

    // Simplified animated elements
    // Moving rectangle
    int rectX = (frameNumber * 3) % (m_settings.frameWidth - 60);
    painter.fillRect(rectX, m_settings.frameHeight / 2, 60, 20, Qt::red);

    // Simple rotating indicator
    painter.setPen(QPen(Qt::green, 3));
    int centerX = m_settings.frameWidth / 2;
    int centerY = m_settings.frameHeight / 2;
    double angle = (frameNumber * 10) % 360;
    double radians = angle * M_PI / 180.0;
    int lineLength = qMin(centerX, centerY) / 3;
    int lineX = centerX + lineLength * cos(radians);
    int lineY = centerY + lineLength * sin(radians);
    painter.drawLine(centerX, centerY, lineX, lineY);

    // Simple pulsing circle
    int radius = 10 + 5 * sin(frameNumber * 0.3);
    painter.fillRect(centerX - radius, centerY + 40 - radius, radius * 2, radius * 2, Qt::yellow);

    // Simple frame border
    painter.setPen(QPen(Qt::black, 2));
    painter.drawRect(1, 1, m_settings.frameWidth - 2, m_settings.frameHeight - 2);

    // Corner markers
    painter.fillRect(5, 5, 10, 10, Qt::magenta);
    painter.fillRect(m_settings.frameWidth - 15, 5, 10, 10, Qt::magenta);
    painter.fillRect(5, m_settings.frameHeight - 15, 10, 10, Qt::magenta);
    painter.fillRect(m_settings.frameWidth - 15, m_settings.frameHeight - 15, 10, 10, Qt::magenta);

    return pixmap;
}

void CameraTestModel::sendFrameDataReliable(const QByteArray &frameData)
{
    const int maxPacketSize = 1300; // Slightly smaller for better reliability
    const int maxRetries = 2;       // Retry failed packets

    if (frameData.size() <= maxPacketSize) {
        // Send in single packet with retry
        for (int retry = 0; retry < maxRetries; retry++) {
            qint64 sent = m_udpSocket->writeDatagram(frameData,
                                                     QHostAddress(m_settings.targetIP),
                                                     m_settings.targetPort);
            if (sent == frameData.size()) {
                break; // Success
            } else if (retry == maxRetries - 1) {
                if (m_framesSent % 10 == 0) { // Don't spam errors
                    emit errorOccurred("Failed to send UDP packet after retries");
                }
            }
            QThread::msleep(1); // Small delay before retry
        }
    } else {
        // Split into multiple packets with delays
        int packetCount = 0;
        int failedPackets = 0;

        for (int i = 0; i < frameData.size(); i += maxPacketSize) {
            int packetSize = qMin(maxPacketSize, frameData.size() - i);
            QByteArray packet = frameData.mid(i, packetSize);

            bool packetSent = false;
            for (int retry = 0; retry < maxRetries; retry++) {
                qint64 sent = m_udpSocket->writeDatagram(packet,
                                                         QHostAddress(m_settings.targetIP),
                                                         m_settings.targetPort);
                if (sent == packet.size()) {
                    packetSent = true;
                    break;
                }
                QThread::msleep(1); // Small delay before retry
            }

            if (!packetSent) {
                failedPackets++;
            }

            packetCount++;

            // Longer delay between packets to reduce network congestion
            if (i + maxPacketSize < frameData.size()) {
                QThread::msleep(2); // Increased from 1ms
            }
        }

        // Log packet loss information
        if (m_framesSent % 30 == 0 && failedPackets > 0) {
            qDebug() << "Frame" << m_framesSent << "sent in" << packetCount << "packets,"
                     << failedPackets << "failed (" << (failedPackets * 100.0 / packetCount) << "% loss)";
        }
    }
}
