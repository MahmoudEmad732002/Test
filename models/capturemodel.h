#ifndef CAPTUREMODEL_H
#define CAPTUREMODEL_H

#include <QObject>
#include <QTimer>
#include <QScreen>
#include <QPixmap>
#include <QGuiApplication>
#include <QStandardPaths>
#include <QDir>
#include <QDateTime>
#include <QWindow>
#include <QProcess>
#include <QBuffer>
#include <QImageWriter>

class CaptureModel : public QObject
{
    Q_OBJECT

public:
    explicit CaptureModel(QObject *parent = nullptr);
    ~CaptureModel();

    // Public methods to be called by ViewModel
    bool startRecording(QWindow *targetWindow = nullptr);
    void stopRecording();
    bool takeSnapshot(QWindow *targetWindow = nullptr);

    bool isRecording() const { return m_isRecording; }
    QString getLastSavedPath() const { return m_lastSavedPath; }
    int getRecordingDuration() const { return m_recordingDuration; }
    void setVideoFormat(const QString &format) { m_videoFormat = format; }
    void setVideoQuality(int quality) { m_videoQuality = quality; }

signals:
    void recordingStarted();
    void recordingStopped(const QString &filePath);
    void snapshotTaken(const QString &filePath);
    void errorOccurred(const QString &error);
    void recordingDurationChanged(int seconds);

private slots:
    void captureFrame();
    void updateRecordingDuration();
    void onFFmpegFinished(int exitCode, QProcess::ExitStatus exitStatus);

private:
    void setupCaptureDirectory();
    QString generateFileName(const QString &suffix) const;
    QPixmap captureWindow(QWindow *window) const;
    QPixmap captureScreen() const;
    bool createVideoFromFrames();
    bool isFFmpegAvailable();
    void saveFrameToTemp(const QPixmap &frame, int frameNumber);

    bool m_isRecording;
    QTimer *m_captureTimer;
    QTimer *m_durationTimer;
    QString m_captureDirectory;
    QString m_tempFramesDirectory;
    QString m_lastSavedPath;
    QWindow *m_targetWindow;
    QList<QPixmap> m_recordedFrames;
    int m_recordingDuration; // in seconds
    int m_frameRate; // frames per second
    QString m_videoFormat; // "mp4", "avi", etc.
    int m_videoQuality; // 1-100
    QProcess *m_ffmpegProcess;
    int m_frameCounter;
};

#endif // CAPTUREMODEL_H
