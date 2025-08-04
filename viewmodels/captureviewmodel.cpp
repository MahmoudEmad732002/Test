#include "CaptureViewModel.h"
#include <QWindow>
#include <QDebug>

CaptureViewModel::CaptureViewModel(QObject *parent)
    : QObject(parent)
    , m_model(new CaptureModel(this))
    , m_targetWindow(nullptr)
    , m_statusMessage("Ready to capture")
    , m_isProcessingVideo(false)
{
    // Connect model signals to viewmodel slots
    connect(m_model, &CaptureModel::recordingStarted,
            this, &CaptureViewModel::onRecordingStarted);
    connect(m_model, &CaptureModel::recordingStopped,
            this, &CaptureViewModel::onRecordingStopped);
    connect(m_model, &CaptureModel::snapshotTaken,
            this, &CaptureViewModel::onSnapshotTaken);
    connect(m_model, &CaptureModel::errorOccurred,
            this, &CaptureViewModel::onErrorOccurred);
    connect(m_model, &CaptureModel::recordingDurationChanged,
            this, &CaptureViewModel::onRecordingDurationChanged);
}

CaptureViewModel::~CaptureViewModel()
{
    // CaptureModel will be automatically deleted as it's a child object
}

bool CaptureViewModel::isRecording() const
{
    return m_model->isRecording();
}

QString CaptureViewModel::recordButtonText() const
{
    if (m_isProcessingVideo) {
        return "Processing...";
    }
    return isRecording() ? "Stop Recording" : "Start Recording";
}

QString CaptureViewModel::recordButtonColor() const
{
    if (m_isProcessingVideo) {
        return "#FF9800"; // Orange when processing
    }
    return isRecording() ? "#F44336" : "#4CAF50"; // Red when recording, green when stopped
}

QString CaptureViewModel::statusMessage() const
{
    return m_statusMessage;
}

int CaptureViewModel::recordingDuration() const
{
    return m_model->getRecordingDuration();
}

QString CaptureViewModel::recordingDurationText() const
{
    return formatDuration(recordingDuration());
}

bool CaptureViewModel::isProcessingVideo() const
{
    return m_isProcessingVideo;
}

void CaptureViewModel::toggleRecording()
{
    if (m_isProcessingVideo) {
        // Don't allow toggle while processing video
        return;
    }

    if (isRecording()) {
        m_model->stopRecording();
        m_isProcessingVideo = true;
        m_statusMessage = "Processing video...";
        emit isProcessingVideoChanged();
        emit statusMessageChanged();
        emit isRecordingChanged(); // Update button text
    } else {
        bool success = m_model->startRecording(m_targetWindow);
        if (!success) {
            m_statusMessage = "Failed to start recording";
            emit statusMessageChanged();
        }
    }
}

void CaptureViewModel::takeSnapshot()
{
    // Emit flash signal first
    emit snapshotFlashRequested();

    // Take the actual snapshot
    bool success = m_model->takeSnapshot(m_targetWindow);
    if (!success) {
        m_statusMessage = "Failed to take snapshot";
        emit statusMessageChanged();
    }
}

void CaptureViewModel::setTargetWindow(QObject *window)
{
    m_targetWindow = qobject_cast<QWindow*>(window);
    if (!m_targetWindow) {
        qWarning() << "Invalid window object provided to CaptureViewModel";
    }
}

void CaptureViewModel::onRecordingStarted()
{
    m_statusMessage = "Recording started...";
    emit isRecordingChanged();
    emit statusMessageChanged();
}

void CaptureViewModel::onRecordingStopped(const QString &filePath)
{
    m_isProcessingVideo = false;

    if (filePath.endsWith(".mp4")) {
        m_statusMessage = QString("Video saved: %1").arg(filePath);
    } else {
        m_statusMessage = QString("Recording saved as image: %1").arg(filePath);
    }

    emit isProcessingVideoChanged();
    emit isRecordingChanged();
    emit statusMessageChanged();
    emit recordingDurationChanged();
    emit captureCompleted(filePath, "recording");
}

void CaptureViewModel::onSnapshotTaken(const QString &filePath)
{
    m_statusMessage = QString("Snapshot saved: %1").arg(filePath);
    emit statusMessageChanged();
    emit captureCompleted(filePath, "snapshot");
}

void CaptureViewModel::onErrorOccurred(const QString &error)
{
    m_isProcessingVideo = false;
    m_statusMessage = QString("Error: %1").arg(error);

    emit isProcessingVideoChanged();
    emit statusMessageChanged();

    // If recording was in progress and failed, update the UI
    if (isRecording()) {
        emit isRecordingChanged();
    }
}

void CaptureViewModel::onRecordingDurationChanged(int seconds)
{
    Q_UNUSED(seconds)
    emit recordingDurationChanged();
}

QString CaptureViewModel::formatDuration(int seconds) const
{
    int minutes = seconds / 60;
    int remainingSeconds = seconds % 60;
    return QString("%1:%2").arg(minutes, 2, 10, QChar('0'))
        .arg(remainingSeconds, 2, 10, QChar('0'));
}
