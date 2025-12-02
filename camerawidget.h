#ifndef CAMERAWIDGET_H
#define CAMERAWIDGET_H

#include <QWidget>
#include <QCamera>
#include <QCameraViewfinder>
#include <QCameraImageCapture>
#include <QMediaRecorder>
#include <QCameraInfo>
#include <QUrl>

class CameraWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CameraWidget(QWidget *parent = nullptr);
    ~CameraWidget();

    void capturePhoto();
    void startRecording();
    void stopRecording();
    bool isRecording() const;
    void toggleCamera();
    bool isCameraActive() const;

signals:
    void imageCaptured(int id, QImage preview);
    void imageSaved(int id, QString fileName);
    void videoSaved(QString fileName);
    void cameraError(QString error);

private:
    QCamera *m_camera;
    QCameraViewfinder *m_viewfinder;
    QCameraImageCapture *m_imageCapture;
    QMediaRecorder *m_mediaRecorder;
    QCamera::State m_cameraState;
    bool m_isRecording;
};

#endif // CAMERAWIDGET_H