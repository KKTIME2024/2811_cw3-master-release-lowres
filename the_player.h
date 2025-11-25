//
//
//

#ifndef CW2_THE_PLAYER_H
#define CW2_THE_PLAYER_H


#include <QApplication>
#include <QMediaPlayer>
#include "the_button.h"
#include <vector>
#include <QTimer>
#include <QTime>

// 播放模式枚举
enum PlayMode {
    Normal,     // 正常播放
    Shuffle,    // 随机播放
    Loop        // 循环播放
};

// 播放速度枚举
enum PlaybackSpeed {
    Speed0_5x = 50,   // 0.5倍速
    Speed1_0x = 100,  // 正常速度
    Speed1_5x = 150,  // 1.5倍速
    Speed2_0x = 200   // 2倍速
};

class ThePlayer : public QMediaPlayer {

Q_OBJECT

private:
    std::vector<TheButtonInfo*>* infos;
    std::vector<TheButton*>* buttons;
    QTimer* mTimer;
    long updateCount = 0;
    PlayMode currentMode = Normal; // 默认播放模式
    TheButtonInfo* currentVideo = nullptr; // 当前播放的视频
    bool isShuffleEnabled = true; // 是否启用随机切换按钮
    std::vector<TheButtonInfo*> favorites; // 收藏的视频
    std::vector<TheButtonInfo*> history; // 播放历史
    int playbackSpeed = Speed1_0x; // 当前播放速度
    int maxHistorySize = 20; // 历史记录最大数量

public:
    ThePlayer() : QMediaPlayer(NULL) {
        setVolume(50); // 设置默认音量为50%
        connect (this, SIGNAL (stateChanged(QMediaPlayer::State)), this, SLOT (playStateChanged(QMediaPlayer::State)) );
        connect (this, SIGNAL (mediaStatusChanged(QMediaPlayer::MediaStatus)), this, SLOT (mediaStatusChanged(QMediaPlayer::MediaStatus)) );

        mTimer = new QTimer(NULL);
        mTimer->setInterval(1000); // 1000ms is one second between ...
        mTimer->start();
        connect( mTimer, SIGNAL (timeout()), SLOT ( shuffle() ) ); // ...running shuffle method
    }

    // all buttons have been setup, store pointers here
    void setContent(std::vector<TheButton*>* b, std::vector<TheButtonInfo*>* i);
    
    // 设置播放模式
    void setPlayMode(PlayMode mode);
    
    // 获取当前播放模式
    PlayMode getPlayMode() const { return currentMode; }
    
    // 启用或禁用随机切换按钮功能
    void setShuffleEnabled(bool enabled);
    
    // 设置播放速度
    void setPlaybackSpeed(int speed);
    
    // 获取当前播放速度
    int getPlaybackSpeed() const { return playbackSpeed; }
    
    // 收藏或取消收藏当前视频
    void toggleFavorite();
    
    // 检查视频是否已收藏
    bool isFavorite(TheButtonInfo* info) const;
    
    // 播放收藏夹中的视频
    void playFavorites(bool shuffle = false);
    
    // 查看视频信息
    QString getVideoInfo(TheButtonInfo* info) const;
    
    // 添加到播放历史
    void addToHistory(TheButtonInfo* info);
    
    // 清空播放历史
    void clearHistory();
    
    // 获取播放历史
    std::vector<TheButtonInfo*> getHistory() const { return history; }
    
    // 获取当前播放的视频
    TheButtonInfo* getCurrentVideo() const { return currentVideo; }

private slots:

    // change the image and video for one button every one second
    void shuffle();

    void playStateChanged (QMediaPlayer::State ms);
    
    // 媒体状态变化处理
    void mediaStatusChanged(QMediaPlayer::MediaStatus status);

public slots:

    // start playing this ButtonInfo
    void jumpTo (TheButtonInfo* button);
    
    // 播放下一个视频
    void playNext();
    
    // 播放上一个视频
    void playPrevious();
};

#endif //CW2_THE_PLAYER_H
