//
//    ______
//   /_  __/___  ____ ___  ___  ____
//   / / / /_/ / / / / / /  __/ /_/ /
//  /_/  \____/_/ /_/ /_/\___/\____/
//              video for sports enthusiasts...
//
//

#include <iostream>
#include <QApplication>
#include <QtMultimediaWidgets/QVideoWidget>
#include <QMediaPlaylist>
#include <string>
#include <vector>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QSlider>
#include <QtWidgets/QLabel>
#include <QtWidgets/QGroupBox>
#include <QtCore/QFileInfo>
#include <QtWidgets/QFileIconProvider>
#include <QDesktopServices>
#include <QImageReader>
#include <QMessageBox>
#include <QtCore/QDir>
#include <QtCore/QDirIterator>
#include <QStyle>
#include <QTimer>
#include "the_player.h"
#include "the_button.h"

// read in videos and thumbnails to this directory
std::vector<TheButtonInfo> getInfoIn (std::string loc) {

    std::vector<TheButtonInfo> out =  std::vector<TheButtonInfo>();
    QDir dir(QString::fromStdString(loc) );
    QDirIterator it(dir);

    while (it.hasNext()) { // for all files

        QString f = it.next();

            if (f.contains("."))

#if defined(_WIN32)
            if (f.contains(".wmv"))  { // windows
#else
            if (f.contains(".mp4") || f.contains("MOV"))  { // mac/linux
#endif

            QString thumb = f.left( f .length() - 4) +".png";
            if (QFile(thumb).exists()) { // if a png thumbnail exists
                QImageReader *imageReader = new QImageReader(thumb);
                    QImage sprite = imageReader->read(); // read the thumbnail
                    if (!sprite.isNull()) {
                        QIcon* ico = new QIcon(QPixmap::fromImage(sprite)); // voodoo to create an icon for the button
                        QUrl* url = new QUrl(QUrl::fromLocalFile( f )); // convert the file location to a generic url
                        out . push_back(TheButtonInfo( url , ico  ) ); // add to the output list
                    }
                    else
                        qDebug() << "warning: skipping video because I couldn't process thumbnail " << thumb << endl;
            }
            else
                qDebug() << "warning: skipping video because I couldn't find thumbnail " << thumb << endl;
        }
    }

    return out;
}


int main(int argc, char *argv[]) {

    // let's just check that Qt is operational first
    qDebug() << "Qt version: " << QT_VERSION_STR << endl;

    // create the Qt Application
    QApplication app(argc, argv);

    // collect all the videos in the folder
    std::vector<TheButtonInfo> videos;

    // 首先尝试使用命令行参数指定的目录
    if (argc == 2)
        videos = getInfoIn( std::string(argv[1]) );

    // 如果命令行参数未指定或未找到视频，则尝试默认的videos目录
    if (videos.size() == 0) {
        videos = getInfoIn("videos");
    }

    if (videos.size() == 0) {
        QMessageBox::information(
                    NULL,
                    QString("Tomeo"),
                    QString("no videos found! Try adding a command line argument with the video folder location."));
        exit(-1);
    }

    // the widget that will show the video
    QVideoWidget *videoWidget = new QVideoWidget;

    // the QMediaPlayer which controls the playback
    ThePlayer *player = new ThePlayer;
    player->setVideoOutput(videoWidget);

    // a row of buttons
    QWidget *buttonWidget = new QWidget();
    // a list of the buttons
    std::vector<TheButton*> buttons;
    // the buttons are arranged horizontally
    QHBoxLayout *layout = new QHBoxLayout();
    buttonWidget->setLayout(layout);


    // create the four buttons
    for ( int i = 0; i < 4; i++ ) {
        TheButton *button = new TheButton(buttonWidget);
        button->connect(button, SIGNAL(jumpTo(TheButtonInfo* )), player, SLOT (jumpTo(TheButtonInfo*))); // when clicked, tell the player to play.
        buttons.push_back(button);
        layout->addWidget(button);
        button->init(&videos.at(i));
    }

    // tell the player what buttons and videos are available
    // 将videos向量转换为视频信息指针向量
    std::vector<TheButtonInfo*>* videoInfos = new std::vector<TheButtonInfo*>();
    for (auto& info : videos) {
        videoInfos->push_back(&info);
    }
    player->setContent(&buttons, videoInfos);
    
    // 创建播放控制区域
    QWidget *controlWidget = new QWidget();
    QVBoxLayout *controlMainLayout = new QVBoxLayout();
    controlWidget->setLayout(controlMainLayout);
    
    // 进度条布局
    QHBoxLayout *progressLayout = new QHBoxLayout();
    QLabel *currentTimeLabel = new QLabel("00:00");
    QSlider *progressSlider = new QSlider(Qt::Horizontal);
    progressSlider->setRange(0, 0); // 初始范围为0
    QLabel *totalTimeLabel = new QLabel("00:00");
    
    progressLayout->addWidget(currentTimeLabel);
    progressLayout->addWidget(progressSlider);
    progressLayout->addWidget(totalTimeLabel);
    
    // 连接进度条信号
    QObject::connect(player, &QMediaPlayer::durationChanged, [progressSlider, totalTimeLabel](qint64 duration) {
        progressSlider->setRange(0, duration);
        // 格式化总时长
        QTime totalTime(0, 0);
        totalTime = totalTime.addMSecs(duration);
        totalTimeLabel->setText(totalTime.toString("mm:ss"));
    });
    
    QObject::connect(player, &QMediaPlayer::positionChanged, [progressSlider, currentTimeLabel](qint64 position) {
        progressSlider->setValue(position);
        // 格式化当前时间
        QTime currentTime(0, 0);
        currentTime = currentTime.addMSecs(position);
        currentTimeLabel->setText(currentTime.toString("mm:ss"));
    });
    
    QObject::connect(progressSlider, &QSlider::sliderMoved, player, &QMediaPlayer::setPosition);
    
    // 按钮布局
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    
    // 上一个按钮
    QPushButton *previousButton = new QPushButton();
    previousButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaSkipBackward));
    QObject::connect(previousButton, &QPushButton::clicked, player, &ThePlayer::playPrevious);
    
    // 播放/暂停按钮
    QPushButton *playButton = new QPushButton();
    playButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaPlay));
    playButton->setFixedSize(32, 32); // 设置按钮大小
    QObject::connect(playButton, &QPushButton::clicked, [player, playButton]() {
        if (player->state() == QMediaPlayer::PlayingState) {
            player->pause();
            playButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaPlay));
        } else {
            player->play();
            playButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaPause));
        }
    });
    
    // 下一个按钮
    QPushButton *nextButton = new QPushButton();
    nextButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaSkipForward));
    QObject::connect(nextButton, &QPushButton::clicked, player, &ThePlayer::playNext);
    
    // 连接播放器状态变化信号
    QObject::connect(player, &QMediaPlayer::stateChanged, [playButton](QMediaPlayer::State state) {
        if (state == QMediaPlayer::PlayingState) {
            playButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaPause));
        } else {
            playButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaPlay));
        }
    });
    
    // 播放模式切换按钮
    QPushButton *modeButton = new QPushButton("播放模式: 正常");
    QObject::connect(modeButton, &QPushButton::clicked, [player, modeButton]() {
        PlayMode currentMode = player->getPlayMode();
        PlayMode nextMode;
        QString modeText;
        
        switch (currentMode) {
            case Normal:
                nextMode = Shuffle;
                modeText = "播放模式: 随机";
                break;
            case Shuffle:
                nextMode = Loop;
                modeText = "播放模式: 循环";
                break;
            case Loop:
                nextMode = Normal;
                modeText = "播放模式: 正常";
                break;
        }
        
        player->setPlayMode(nextMode);
        modeButton->setText(modeText);
    });
    
    // 播放速度控制按钮
    QPushButton *speedButton = new QPushButton("速度: 1.0x");
    QObject::connect(speedButton, &QPushButton::clicked, [player, speedButton]() {
        int currentSpeed = player->getPlaybackSpeed();
        int nextSpeed;
        QString speedText;
        
        switch (currentSpeed) {
            case Speed1_0x:
                nextSpeed = Speed1_5x;
                speedText = "速度: 1.5x";
                break;
            case Speed1_5x:
                nextSpeed = Speed2_0x;
                speedText = "速度: 2.0x";
                break;
            case Speed2_0x:
                nextSpeed = Speed0_5x;
                speedText = "速度: 0.5x";
                break;
            case Speed0_5x:
                nextSpeed = Speed1_0x;
                speedText = "速度: 1.0x";
                break;
            default:
                nextSpeed = Speed1_0x;
                speedText = "速度: 1.0x";
                break;
        }
        
        player->setPlaybackSpeed(nextSpeed);
        speedButton->setText(speedText);
    });
    
    // 收藏按钮
    QPushButton *favoriteButton = new QPushButton("收藏");
    favoriteButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaSeekForward)); // 使用一个星形或收藏图标
    QObject::connect(favoriteButton, &QPushButton::clicked, [player, favoriteButton]() {
        player->toggleFavorite();
        // 更新按钮状态
        if (player->getCurrentVideo()) {
            if (player->isFavorite(player->getCurrentVideo())) {
                favoriteButton->setText("取消收藏");
                favoriteButton->setStyleSheet("color: gold;");
            } else {
                favoriteButton->setText("收藏");
                favoriteButton->setStyleSheet("");
            }
        }
    });
    
    // 查看视频信息按钮
    QPushButton *infoButton = new QPushButton("信息");
    infoButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MessageBoxInformation));
    QObject::connect(infoButton, &QPushButton::clicked, [player]() {
        if (player->getCurrentVideo()) {
            QString info = player->getVideoInfo(player->getCurrentVideo());
            QMessageBox::information(nullptr, "视频信息", info);
        }
    });
    
    // 播放收藏夹按钮
    QPushButton *favoritesButton = new QPushButton("收藏夹");
    QObject::connect(favoritesButton, &QPushButton::clicked, [player]() {
        player->playFavorites(false); // 顺序播放收藏的视频
    });
    
    // 随机播放收藏夹按钮
    QPushButton *shuffleFavoritesButton = new QPushButton("随机收藏");
    QObject::connect(shuffleFavoritesButton, &QPushButton::clicked, [player]() {
        player->playFavorites(true); // 随机播放收藏的视频
    });
    
    // 音量控制滑块
    QLabel *volumeLabel = new QLabel("音量:");
    QSlider *volumeSlider = new QSlider(Qt::Horizontal);
    volumeSlider->setRange(0, 100);
    volumeSlider->setValue(50);  // 设置默认音量为50%
    player->setVolume(50);
    QObject::connect(volumeSlider, &QSlider::valueChanged, player, &QMediaPlayer::setVolume);
    
    // 静音按钮
    QPushButton *muteButton = new QPushButton();
    muteButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaVolume));
    QObject::connect(muteButton, &QPushButton::clicked, [player, muteButton, volumeSlider]() {
        if (player->isMuted()) {
            player->setMuted(false);
            muteButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaVolume));
        } else {
            player->setMuted(true);
            muteButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaVolume));
        }
    });
    
    // 全屏按钮
    QPushButton *fullScreenButton = new QPushButton();
    fullScreenButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_TitleBarMaxButton));
    QObject::connect(fullScreenButton, &QPushButton::clicked, [videoWidget]() {
        if (videoWidget->isFullScreen()) {
            videoWidget->showNormal();
        } else {
            videoWidget->showFullScreen();
        }
    });
    
    // 将控件添加到按钮布局
    buttonLayout->addWidget(previousButton);
    buttonLayout->addWidget(playButton);
    buttonLayout->addWidget(nextButton);
    buttonLayout->addWidget(modeButton);
    buttonLayout->addWidget(speedButton);
    buttonLayout->addWidget(favoriteButton);
    buttonLayout->addWidget(infoButton);
    buttonLayout->addWidget(favoritesButton);
    buttonLayout->addWidget(shuffleFavoritesButton);
    buttonLayout->addWidget(volumeLabel);
    buttonLayout->addWidget(volumeSlider);
    buttonLayout->addWidget(muteButton);
    buttonLayout->addWidget(fullScreenButton);
    
    // 添加进度条和按钮布局到主控制布局
    controlMainLayout->addLayout(progressLayout);
    controlMainLayout->addLayout(buttonLayout);

    // create the main window and layout
    QWidget window;
    QVBoxLayout *top = new QVBoxLayout();
    window.setLayout(top);
    window.setWindowTitle("tomeo");
    window.setMinimumSize(800, 680);

    // add the video, controls and the buttons to the top level widget
    top->addWidget(videoWidget);
    top->addWidget(controlWidget);
    top->addWidget(buttonWidget);
    top->setStretch(0, 3);  // 视频区域占比更大
    top->setStretch(1, 1);
    top->setStretch(2, 1);
    
    // showtime!
    window.show();

    // wait for the app to terminate
    return app.exec();
}