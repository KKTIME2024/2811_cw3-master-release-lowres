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

std::vector<TheButtonInfo> getInfoIn(std::string loc) {

    std::vector<TheButtonInfo> out =  std::vector<TheButtonInfo>();
    QDir dir(QString::fromStdString(loc));
    QDirIterator it(dir);

    while (it.hasNext()) {

        QString f = it.next();

        if (f.contains(".")) {
#if defined(_WIN32)
            if (f.contains(".wmv") || f.contains(".mp4") || f.contains(".MOV"))  {
#else
            if (f.contains(".mp4") || f.contains("MOV"))  {
#endif

            QString thumb = f.left(f.length() - 4) + ".png";
            if (QFile(thumb).exists()) {
                QImageReader *imageReader = new QImageReader(thumb);
                    QImage sprite = imageReader->read();
                    if (!sprite.isNull()) {
                        QIcon* ico = new QIcon(QPixmap::fromImage(sprite));
                        QUrl* url = new QUrl(QUrl::fromLocalFile(f));
                        out.push_back(TheButtonInfo(url, ico));
                    }
                    else
                        qDebug() << "warning: skipping video because I couldn't process thumbnail " << thumb << Qt::endl;
            }
            else
                qDebug() << "warning: skipping video because I couldn't find thumbnail " << thumb << Qt::endl;
            }
        }
    }

    return out;
}

int main(int argc, char *argv[]) {

    qDebug() << "Qt version: " << QT_VERSION_STR << Qt::endl;

    QApplication app(argc, argv);

    std::vector<TheButtonInfo> videos;

    if (argc == 2)
        videos = getInfoIn(std::string(argv[1]));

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

    QVideoWidget *videoWidget = new QVideoWidget;

    ThePlayer *player = new ThePlayer;
    player->setVideoOutput(videoWidget);

    QWidget *buttonWidget = new QWidget();
    std::vector<TheButton*> buttons;
    QHBoxLayout *layout = new QHBoxLayout();
    buttonWidget->setLayout(layout);

    for (int i = 0; i < 4; i++) {
        TheButton *button = new TheButton(buttonWidget);
        QObject::connect(button, &TheButton::jumpTo, player, &ThePlayer::jumpTo);
        buttons.push_back(button);
        layout->addWidget(button);
        button->init(&videos.at(i));
    }

    std::vector<TheButtonInfo*>* videoInfos = new std::vector<TheButtonInfo*>();
    for (auto& info : videos) {
        videoInfos->push_back(&info);
    }
    player->setContent(&buttons, videoInfos);
    
    QWidget *controlWidget = new QWidget();
    QVBoxLayout *controlMainLayout = new QVBoxLayout();
    controlWidget->setLayout(controlMainLayout);
    
    QHBoxLayout *progressLayout = new QHBoxLayout();
    QLabel *currentTimeLabel = new QLabel("00:00");
    QSlider *progressSlider = new QSlider(Qt::Horizontal);
    progressSlider->setRange(0, 0);
    QLabel *totalTimeLabel = new QLabel("00:00");
    
    progressLayout->addWidget(currentTimeLabel);
    progressLayout->addWidget(progressSlider);
    progressLayout->addWidget(totalTimeLabel);
    
    QObject::connect(player, &QMediaPlayer::durationChanged, [progressSlider, totalTimeLabel](qint64 duration) {
        progressSlider->setRange(0, duration);
        QTime totalTime(0, 0);
        totalTime = totalTime.addMSecs(duration);
        totalTimeLabel->setText(totalTime.toString("mm:ss"));
    });
    
    QObject::connect(player, &QMediaPlayer::positionChanged, [progressSlider, currentTimeLabel](qint64 position) {
        progressSlider->setValue(position);
        QTime currentTime(0, 0);
        currentTime = currentTime.addMSecs(position);
        currentTimeLabel->setText(currentTime.toString("mm:ss"));
    });
    
    QObject::connect(progressSlider, &QSlider::sliderMoved, player, &QMediaPlayer::setPosition);
    
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    
    QPushButton *previousButton = new QPushButton();
    previousButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaSkipBackward));
    QObject::connect(previousButton, &QPushButton::clicked, player, &ThePlayer::playPrevious);
    
    QPushButton *playButton = new QPushButton();
    playButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaPlay));
    playButton->setFixedSize(32, 32);
    QObject::connect(playButton, &QPushButton::clicked, [player, playButton]() {
        if (player->state() == QMediaPlayer::PlayingState) {
            player->pause();
            playButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaPlay));
        } else {
            player->play();
            playButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaPause));
        }
    });
    
    QPushButton *nextButton = new QPushButton();
    nextButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaSkipForward));
    QObject::connect(nextButton, &QPushButton::clicked, player, &ThePlayer::playNext);
    
    QObject::connect(player, &QMediaPlayer::stateChanged, [playButton](QMediaPlayer::State state) {
        if (state == QMediaPlayer::PlayingState) {
            playButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaPause));
        } else {
            playButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaPlay));
        }
    });
    
    QPushButton *modeButton = new QPushButton("Play Mode: Normal");
    QObject::connect(modeButton, &QPushButton::clicked, [player, modeButton]() {
        PlayMode currentMode = player->getPlayMode();
        PlayMode nextMode;
        QString modeText;
        
        switch (currentMode) {
            case Normal:
                nextMode = Shuffle;
                modeText = "Play Mode: Shuffle";
                break;
            case Shuffle:
                nextMode = Loop;
                modeText = "Play Mode: Loop";
                break;
            case Loop:
                nextMode = Normal;
                modeText = "Play Mode: Normal";
                break;
        }
        
        player->setPlayMode(nextMode);
        modeButton->setText(modeText);
    });
    
    QPushButton *speedButton = new QPushButton("Speed: 1.0x");
    QObject::connect(speedButton, &QPushButton::clicked, [player, speedButton]() {
        int currentSpeed = player->getPlaybackSpeed();
        int nextSpeed;
        QString speedText;
        
        switch (currentSpeed) {
            case Speed1_0x:
                nextSpeed = Speed1_5x;
                speedText = "Speed: 1.5x";
                break;
            case Speed1_5x:
                nextSpeed = Speed2_0x;
                speedText = "Speed: 2.0x";
                break;
            case Speed2_0x:
                nextSpeed = Speed0_5x;
                speedText = "Speed: 0.5x";
                break;
            case Speed0_5x:
                nextSpeed = Speed1_0x;
                speedText = "Speed: 1.0x";
                break;
            default:
                nextSpeed = Speed1_0x;
                speedText = "Speed: 1.0x";
                break;
        }
        
        player->setPlaybackSpeed(nextSpeed);
        speedButton->setText(speedText);
    });
    
    QPushButton *favoriteButton = new QPushButton("Favorite");
    favoriteButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaSeekForward));
    QObject::connect(favoriteButton, &QPushButton::clicked, [player, favoriteButton]() {
        player->toggleFavorite();
        if (player->getCurrentVideo()) {
            if (player->isFavorite(player->getCurrentVideo())) {
                favoriteButton->setText("Unfavorite");
                favoriteButton->setStyleSheet("color: gold;");
            } else {
                favoriteButton->setText("Favorite");
                favoriteButton->setStyleSheet("");
            }
        }
    });
    
    QPushButton *infoButton = new QPushButton("Info");
    infoButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MessageBoxInformation));
    QObject::connect(infoButton, &QPushButton::clicked, [player]() {
        if (player->getCurrentVideo()) {
            QString info = player->getVideoInfo(player->getCurrentVideo());
            QMessageBox::information(nullptr, "Video Info", info);
        }
    });
    
    QPushButton *favoritesButton = new QPushButton("Favorites");
    QObject::connect(favoritesButton, &QPushButton::clicked, [player]() {
        player->playFavorites(false);
    });
    
    QPushButton *shuffleFavoritesButton = new QPushButton("Shuffle Favorites");
    QObject::connect(shuffleFavoritesButton, &QPushButton::clicked, [player]() {
        player->playFavorites(true);
    });
    
    QLabel *volumeLabel = new QLabel("Volume:");
    QSlider *volumeSlider = new QSlider(Qt::Horizontal);
    volumeSlider->setRange(0, 100);
    volumeSlider->setValue(50);
    player->setVolume(50);
    QObject::connect(volumeSlider, &QSlider::valueChanged, player, &QMediaPlayer::setVolume);
    
    QPushButton *muteButton = new QPushButton();
    muteButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaVolume));
    QObject::connect(muteButton, &QPushButton::clicked, [player, muteButton, volumeSlider]() {
        if (player->isMuted()) {
            player->setMuted(false);
            muteButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaVolume));
        } else {
            player->setMuted(true);
            muteButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaVolumeMuted));
        }
    });
    
    QPushButton *fullScreenButton = new QPushButton();
    fullScreenButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_TitleBarMaxButton));
    QObject::connect(fullScreenButton, &QPushButton::clicked, [videoWidget]() {
        if (videoWidget->isFullScreen()) {
            videoWidget->showNormal();
        } else {
            videoWidget->showFullScreen();
        }
    });
    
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
    
    controlMainLayout->addLayout(progressLayout);
    controlMainLayout->addLayout(buttonLayout);

    QWidget window;
    QVBoxLayout *top = new QVBoxLayout();
    window.setLayout(top);
    window.setWindowTitle("tomeo");
    window.setMinimumSize(800, 680);

    top->addWidget(videoWidget);
    top->addWidget(controlWidget);
    top->addWidget(buttonWidget);
    top->setStretch(0, 3);
    top->setStretch(1, 1);
    top->setStretch(2, 1);
    
    window.show();

    return app.exec();
}