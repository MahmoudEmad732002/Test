#ifndef CAPTUREVIEWMODEL_H
#define CAPTUREVIEWMODEL_H

#include <QObject>
#include <QQmlEngine>
#include <QWindow>
#include "models/CaptureModel.h"

class CaptureViewModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool isRecording READ isRecording NOTIFY isRecordingChanged)
    Q_PROPERTY(QString recordButtonText READ recordButtonText NOTIFY isRecordingChanged)
    Q_PROPERTY(QString recordButtonColor READ recordButtonColor NOTIFY isRecordingChanged)
    Q_PROPERTY(QString statusMessage READ statusMessage NOTIFY statusMessageChanged)
    Q_PROPERTY(int recordingDuration READ recordingDuration NOTIFY recordingDurationChanged)
    Q_PROPERTY(QString recordingDurationText READ recordingDurationText NOTIFY recordingDurationChanged)
    Q_PROPERTY(bool isProcessingVideo READ isProcessingVideo NOTIFY isProcessingVideoChanged)

public:
    explicit CaptureViewModel(QObject *parent = nullptr);
    ~CaptureViewModel();

    // Property getters
    bool isRecording() const;
    QString recordButtonText() const;
    QString recordButtonColor() const;
    QString statusMessage() const;
    int recordingDuration() const;
    QString recordingDurationText() const;
    bool isProcessingVideo() const;

    // QML callable methods
    Q_INVOKABLE void toggleRecording();
    Q_INVOKABLE void takeSnapshot();
    Q_INVOKABLE void setTargetWindow(QObject *window);

signals:
    void isRecordingChanged();
    void statusMessageChanged();
    void recordingDurationChanged();
    void isProcessingVideoChanged();
    void snapshotFlashRequested(); // Signal to trigger white flash in QML
    void captureCompleted(const QString &filePath, const QString &type); // "recording" or "snapshot"

private slots:
    void onRecordingStarted();
    void onRecordingStopped(const QString &filePath);
    void onSnapshotTaken(const QString &filePath);
    void onErrorOccurred(const QString &error);
    void onRecordingDurationChanged(int seconds);

private:
    CaptureModel *m_model;
    QWindow *m_targetWindow;
    QString m_statusMessage;
    bool m_isProcessingVideo;

    QString formatDuration(int seconds) const;
};

#endif // CAPTUREVIEWMODEL_H
