#include "camerawidget.h"
#include <QVBoxLayout>
#include <QCameraInfo>
#include <QStandardPaths>
#include <QDir>
#include <QDateTime>
#include <QDebug>

CameraWidget::CameraWidget(QWidget *parent)
    : QWidget(parent)
{
    // 选摄像头（优先后置）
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
    }

    // 创建核心对象
    m_camera       = new QCamera(cameraInfo, this);
    m_viewfinder   = new QCameraViewfinder(this);
    m_imageCapture = new QCameraImageCapture(m_camera, this);

    // 绑定关系
    m_camera->setViewfinder(m_viewfinder);

    // 布局
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(m_viewfinder);

    // 创建保存目录
    QDir().mkpath(QStandardPaths::writableLocation(QStandardPaths::PicturesLocation) + "/Tomeo");

    // 信号连接
    connect(m_imageCapture, &QCameraImageCapture::imageCaptured, this, &CameraWidget::imageCaptured);
    connect(m_imageCapture, &QCameraImageCapture::imageSaved,   this, &CameraWidget::imageSaved);

    // 启动摄像头
    m_camera->start();
    qDebug() << "Camera started successfully";
}

CameraWidget::~CameraWidget()
{
    if (m_camera && m_camera->state() == QCamera::ActiveState)
        m_camera->stop();
}

void CameraWidget::capturePhoto()
{
    QString dir  = QStandardPaths::writableLocation(QStandardPaths::PicturesLocation) + "/Tomeo";
    QString name = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss") + ".jpg";
    QString path = QDir(dir).filePath(name);

    m_imageCapture->capture(path);
}
