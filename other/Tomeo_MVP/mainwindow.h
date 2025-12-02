#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QImage>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class PhotoManager;
class CameraWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnCapture_clicked();
    void on_btnHistory_clicked();
    void onImageCaptured(int id, const QImage &preview);
    void onImageSaved(int id, const QString &fileName);

private:
    Ui::MainWindow *ui;
    CameraWidget *m_cameraWidget;
    PhotoManager *m_photoManager;
};

#endif // MAINWINDOW_H
