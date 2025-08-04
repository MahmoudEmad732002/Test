#include "CaptureModel.h"
#include <QDebug>
#include <QImageWriter>

CaptureModel::CaptureModel(QObject *parent)
    : QObject(parent)
    , m_isRecording(false)
    , m_captureTimer(new QTimer(this))
    , m_durationTimer(new QTimer(this))
    , m_targetWindow(nullptr)
    , m_recordingDuration(0)
    , m_frameRate(30) // 30 FPS for better video quality
    , m_videoFormat("mp4")
    , m_videoQuality(85)
    , m_ffmpegProcess(nullptr)
    , m_frameCounter(0)
{
    setupCaptureDirectory();

    // Setup capture timer for recording frames
    m_captureTimer->setInterval(1000 / m_frameRate); // Convert FPS to milliseconds
    connect(m_captureTimer, &QTimer::timeout, this, &CaptureModel::captureFrame);

    // Setup duration timer (updates every second)
    m_durationTimer->setInterval(1000);
    connect(m_durationTimer, &QTimer::timeout, this, &CaptureModel::updateRecordingDuration);
}

CaptureModel::~CaptureModel()
{
    if (m_isRecording) {
        stopRecording();
    }
}

void CaptureModel::setupCaptureDirectory()
{
    QString documentsPath = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    m_captureDirectory = documentsPath + "/AppCaptures";
    m_tempFramesDirectory = m_captureDirectory + "/temp_frames";

    QDir dir;
    if (!dir.exists(m_captureDirectory)) {
        if (!dir.mkpath(m_captureDirectory)) {
            qWarning() << "Failed to create capture directory:" << m_captureDirectory;
            m_captureDirectory = documentsPath; // Fallback to documents
        }
    }

    // Create temp frames directory
    if (!dir.exists(m_tempFramesDirectory)) {
        dir.mkpath(m_tempFramesDirectory);
    }
}

QString CaptureModel::generateFileName(const QString &suffix) const
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd_hh-mm-ss");
    return m_captureDirectory + QString("/capture_%1.%2").arg(timestamp, suffix);
}

QPixmap CaptureModel::captureWindow(QWindow *window) const
{
    if (!window) {
        return captureScreen();
    }

    // Get the screen that contains the window
    QScreen *screen = window->screen();
    if (!screen) {
        screen = QGuiApplication::primaryScreen();
    }

    // Capture the window area
    QRect windowRect = window->geometry();
    return screen->grabWindow(0, windowRect.x(), windowRect.y(),
                              windowRect.width(), windowRect.height());
}

QPixmap CaptureModel::captureScreen() const
{
    QScreen *screen = QGuiApplication::primaryScreen();
    if (!screen) {
        return QPixmap();
    }

    return screen->grabWindow(0);
}

bool CaptureModel::startRecording(QWindow *targetWindow)
{
    if (m_isRecording) {
        qWarning() << "Recording already in progress";
        return false;
    }

    m_targetWindow = targetWindow;
    m_recordedFrames.clear();
    m_recordingDuration = 0;
    m_frameCounter = 0;

    // Clear temp frames directory
    QDir tempDir(m_tempFramesDirectory);
    tempDir.removeRecursively();
    tempDir.mkpath(".");

    // Test capture to ensure it works
    QPixmap testCapture = captureWindow(m_targetWindow);
    if (testCapture.isNull()) {
        emit errorOccurred("Failed to capture screen. Recording cannot start.");
        return false;
    }

    m_isRecording = true;
    m_captureTimer->start();
    m_durationTimer->start();

    emit recordingStarted();
    qDebug() << "Video recording started at" << m_frameRate << "FPS";

    return true;
}

void CaptureModel::stopRecording()
{
    if (!m_isRecording) {
        return;
    }

    m_isRecording = false;
    m_captureTimer->stop();
    m_durationTimer->stop();

    qDebug() << "Stopping recording. Captured" << m_frameCounter << "frames";

    // Create video from captured frames
    if (m_frameCounter > 0) {
        if (createVideoFromFrames()) {
            qDebug() << "Video creation started...";
            // Video path will be set when FFmpeg finishes
        } else {
            // Fallback: save the last frame as PNG
            if (!m_recordedFrames.isEmpty()) {
                QString fallbackFileName = generateFileName("png");
                QPixmap lastFrame = m_recordedFrames.last();
                if (lastFrame.save(fallbackFileName, "PNG")) {
                    m_lastSavedPath = fallbackFileName;
                    emit recordingStopped(fallbackFileName);
                } else {
                    emit errorOccurred("Failed to save recording");
                }
            }
            m_recordedFrames.clear();
            m_recordingDuration = 0;
        }
    } else {
        emit errorOccurred("No frames were captured");
        m_recordingDuration = 0;
    }
}

bool CaptureModel::takeSnapshot(QWindow *targetWindow)
{
    QPixmap screenshot = captureWindow(targetWindow);

    if (screenshot.isNull()) {
        emit errorOccurred("Failed to capture screenshot");
        return false;
    }

    QString fileName = generateFileName("png");

    if (screenshot.save(fileName, "PNG")) {
        m_lastSavedPath = fileName;
        emit snapshotTaken(fileName);
        qDebug() << "Snapshot saved to:" << fileName;
        return true;
    } else {
        emit errorOccurred("Failed to save snapshot");
        return false;
    }
}

void CaptureModel::captureFrame()
{
    if (!m_isRecording) {
        return;
    }

    QPixmap frame = captureWindow(m_targetWindow);
    if (!frame.isNull()) {
        // Save frame to temporary directory for FFmpeg
        saveFrameToTemp(frame, m_frameCounter);

        // Keep a limited number of frames in memory for fallback
        m_recordedFrames.append(frame);
        const int maxFramesInMemory = 60; // Keep last 2 seconds at 30fps
        if (m_recordedFrames.size() > maxFramesInMemory) {
            m_recordedFrames.removeFirst();
        }

        m_frameCounter++;
    }
}

void CaptureModel::updateRecordingDuration()
{
    if (m_isRecording) {
        m_recordingDuration++;
        emit recordingDurationChanged(m_recordingDuration);
    }
}

bool CaptureModel::isFFmpegAvailable()
{
    QProcess process;
    process.start("ffmpeg", QStringList() << "-version");
    process.waitForFinished(3000);
    return process.exitCode() == 0;
}

void CaptureModel::saveFrameToTemp(const QPixmap &frame, int frameNumber)
{
    QString framePath = m_tempFramesDirectory + QString("/frame_%1.png").arg(frameNumber, 6, 10, QChar('0'));
    frame.save(framePath, "PNG");
}

bool CaptureModel::createVideoFromFrames()
{
    if (!isFFmpegAvailable()) {
        qWarning() << "FFmpeg not available. Cannot create video.";
        return false;
    }

    QString videoFileName = generateFileName(m_videoFormat);
    QString framePattern = m_tempFramesDirectory + "/frame_%06d.png";

    QStringList arguments;
    arguments << "-y" // Overwrite output file
              << "-framerate" << QString::number(m_frameRate)
              << "-i" << framePattern
              << "-c:v" << "libx264"
              << "-pix_fmt" << "yuv420p"
              << "-crf" << QString::number(51 - (m_videoQuality * 51 / 100)) // Convert quality to CRF
              << videoFileName;

    m_ffmpegProcess = new QProcess(this);
    connect(m_ffmpegProcess, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &CaptureModel::onFFmpegFinished);

    qDebug() << "Starting FFmpeg with arguments:" << arguments;
    m_ffmpegProcess->start("ffmpeg", arguments);

    m_lastSavedPath = videoFileName;
    return true;
}

void CaptureModel::onFFmpegFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    Q_UNUSED(exitStatus)

    if (exitCode == 0) {
        qDebug() << "Video created successfully:" << m_lastSavedPath;
        emit recordingStopped(m_lastSavedPath);
    } else {
        qWarning() << "FFmpeg failed with exit code:" << exitCode;
        qWarning() << "FFmpeg error:" << m_ffmpegProcess->readAllStandardError();

        // Fallback: save last frame as PNG
        if (!m_recordedFrames.isEmpty()) {
            QString fallbackFileName = generateFileName("png");
            QPixmap lastFrame = m_recordedFrames.last();
            if (lastFrame.save(fallbackFileName, "PNG")) {
                m_lastSavedPath = fallbackFileName;
                emit recordingStopped(fallbackFileName);
            } else {
                emit errorOccurred("Failed to create video and save fallback image");
            }
        } else {
            emit errorOccurred("Failed to create video");
        }
    }

    // Clean up
    m_recordedFrames.clear();
    m_recordingDuration = 0;

    // Clean up temp frames
    QDir tempDir(m_tempFramesDirectory);
    tempDir.removeRecursively();
    tempDir.mkpath(".");

    // Clean up FFmpeg process
    m_ffmpegProcess->deleteLater();
    m_ffmpegProcess = nullptr;
}
