#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "camerawidget.h"
#include "photomanager.h"
#include "historydialog.h"

#include <QMessageBox>
#include <QPixmap>
#include <QBoxLayout>   // 关键：加这行解决 insertWidget

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle(tr("Tomeo - 留影"));
    setWindowIcon(QIcon("images/icon.gif"));

    m_photoManager = new PhotoManager(this);
    m_cameraWidget = new CameraWidget(this);

    // 正确插入摄像头（解决 insertWidget 报错）
    static_cast<QBoxLayout*>(ui->centralwidget->layout())->insertWidget(1, m_cameraWidget);

    // 手动连接按钮（避免 .ui 自动连接 bug）
    connect(ui->btnCapture, &QPushButton::clicked, this, &MainWindow::on_btnCapture_clicked);
    connect(ui->btnHistory, &QPushButton::clicked, this, &MainWindow::on_btnHistory_clicked);

    connect(m_cameraWidget, &CameraWidget::imageCaptured, this, &MainWindow::onImageCaptured);
    connect(m_cameraWidget, &CameraWidget::imageSaved,   this, &MainWindow::onImageSaved);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btnCapture_clicked()
{
    m_cameraWidget->capturePhoto();
}

void MainWindow::on_btnHistory_clicked()
{
    HistoryDialog dlg(m_photoManager->photoList(), this);
    dlg.exec();
}

void MainWindow::onImageCaptured(int, const QImage &preview)
{
    ui->labelPreview->setPixmap(QPixmap::fromImage(preview).scaled(
        ui->labelPreview->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
}

void MainWindow::onImageSaved(int, const QString &fileName)
{
    m_photoManager->addPhoto(fileName);
    QMessageBox::information(this, tr("保存成功"), tr("照片已保存：\n%1").arg(fileName));
}
