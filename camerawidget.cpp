#include "camerawidget.h"
#include <QVBoxLayout>
#include <QCameraInfo>
#include <QStandardPaths>
#include <QDir>
#include <QDateTime>
#include <QDebug>
#include <QVideoEncoderSettings>
#include <QUrl>
#include <QMediaRecorder>

CameraWidget::CameraWidget(QWidget *parent)
    : QWidget(parent)
    , m_camera(nullptr)
    , m_viewfinder(nullptr)
    , m_imageCapture(nullptr)
    , m_mediaRecorder(nullptr)
    , m_cameraState(QCamera::UnloadedState)
    , m_isRecording(false)
{
    // 查找可用摄像头
    const QList<QCameraInfo> cameras = QCameraInfo::availableCameras();
    QCameraInfo cameraInfo;
    
    if (!cameras.isEmpty()) {
        cameraInfo = cameras.first(); // 默认使用第一个摄像头
        
        // 尝试找到后置摄像头
        for (const QCameraInfo &cam : cameras) {
            if (cam.description().contains("back", Qt::CaseInsensitive) ||
                cam.description().contains("后", Qt::CaseInsensitive)) {
                cameraInfo = cam;
                break;
            }
        }
        
        // 创建核心对象
        m_camera       = new QCamera(cameraInfo, this);
        m_viewfinder   = new QCameraViewfinder(this);
        m_imageCapture = new QCameraImageCapture(m_camera, this);
        m_mediaRecorder = new QMediaRecorder(m_camera, this);
        
        // 绑定关系
        m_camera->setViewfinder(m_viewfinder);
        
        // 配置录制设置
        QVideoEncoderSettings settings;
        settings.setResolution(1280, 720);
        settings.setFrameRate(30.0);
        settings.setQuality(QMultimedia::HighQuality);
        m_mediaRecorder->setVideoSettings(settings);
        
        // 布局
        QVBoxLayout *layout = new QVBoxLayout(this);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->addWidget(m_viewfinder);
        
        // 创建保存目录
        QDir().mkpath(QStandardPaths::writableLocation(QStandardPaths::PicturesLocation) + "/Tomeo/Photos");
        QDir().mkpath(QStandardPaths::writableLocation(QStandardPaths::MoviesLocation) + "/Tomeo/Videos");
        
        // 信号连接
        connect(m_imageCapture, &QCameraImageCapture::imageCaptured, this, &CameraWidget::imageCaptured);
        connect(m_imageCapture, &QCameraImageCapture::imageSaved,   this, &CameraWidget::imageSaved);
        connect(m_mediaRecorder, &QMediaRecorder::stateChanged, [this](QMediaRecorder::State state) {
            if (state == QMediaRecorder::StoppedState && m_isRecording) {
                m_isRecording = false;
                emit videoSaved(m_mediaRecorder->outputLocation().toLocalFile());
            }
        });
        connect(m_camera, QOverload<QCamera::Error>::of(&QCamera::error), [this](QCamera::Error error) {
            Q_UNUSED(error);
            emit cameraError(m_camera->errorString());
        });
        
        // 启动摄像头
        m_camera->start();
        m_cameraState = QCamera::ActiveState;
        qDebug() << "Camera started successfully";
    }
    else {
        qDebug() << "No cameras found";
        emit cameraError("No cameras found");
    }
}

CameraWidget::~CameraWidget()
{
    if (m_mediaRecorder && m_mediaRecorder->state() == QMediaRecorder::RecordingState) {
        m_mediaRecorder->stop();
    }
    
    if (m_camera && m_camera->state() == QCamera::ActiveState) {
        m_camera->stop();
    }
    
    delete m_mediaRecorder;
    delete m_imageCapture;
    delete m_viewfinder;
    delete m_camera;
}

void CameraWidget::capturePhoto()
{
    if (!m_camera || m_camera->state() != QCamera::ActiveState) {
        qDebug() << "Camera not active";
        return;
    }
    
    QString dir = QStandardPaths::writableLocation(QStandardPaths::PicturesLocation) + "/Tomeo/Photos";
    QString name = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss") + ".jpg";
    QString path = QDir(dir).filePath(name);
    
    m_imageCapture->capture(path);
    qDebug() << "Photo captured, saving to" << path;
}

void CameraWidget::startRecording()
{
    if (!m_camera || m_camera->state() != QCamera::ActiveState || m_isRecording) {
        qDebug() << "Cannot start recording: camera not active or already recording";
        return;
    }
    
    QString dir = QStandardPaths::writableLocation(QStandardPaths::MoviesLocation) + "/Tomeo/Videos";
    QString name = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss") + ".mp4";
    QString path = QDir(dir).filePath(name);
    
    m_mediaRecorder->setOutputLocation(QUrl::fromLocalFile(path));
    m_mediaRecorder->record();
    m_isRecording = true;
    qDebug() << "Recording started, saving to" << path;
}

void CameraWidget::stopRecording()
{
    if (!m_mediaRecorder || m_mediaRecorder->state() != QMediaRecorder::RecordingState) {
        qDebug() << "Not recording";
        return;
    }
    
    m_mediaRecorder->stop();
    m_isRecording = false;
    qDebug() << "Recording stopped";
}

bool CameraWidget::isRecording() const
{
    return m_isRecording;
}

void CameraWidget::toggleCamera()
{
    if (!m_camera) {
        return;
    }
    
    if (m_camera->state() == QCamera::ActiveState) {
        if (m_mediaRecorder && m_mediaRecorder->state() == QMediaRecorder::RecordingState) {
            m_mediaRecorder->stop();
            m_isRecording = false;
        }
        m_camera->stop();
        m_cameraState = QCamera::LoadedState;
        qDebug() << "Camera stopped";
    }
    else {
        m_camera->start();
        m_cameraState = QCamera::ActiveState;
        qDebug() << "Camera started";
    }
}

bool CameraWidget::isCameraActive() const
{
    return m_camera && m_cameraState == QCamera::ActiveState;
}
