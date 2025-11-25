//
//
//

#include "the_player.h"
#include <QDebug>
#include <random>
#include <algorithm>

// all buttons have been setup, store pointers here
void ThePlayer::setContent(std::vector<TheButton*>* b, std::vector<TheButtonInfo*>* i) {
    buttons = b;
    infos = i;
    if (buttons->size() > 0 && buttons->at(0)->info) {
        jumpTo(buttons->at(0)->info);
    }
}

// 设置播放模式
void ThePlayer::setPlayMode(PlayMode mode) {
    this->currentMode = mode;
}

// 启用或禁用随机切换按钮功能
void ThePlayer::setShuffleEnabled(bool enabled) {
    this->isShuffleEnabled = enabled;
}

// change the image and video for one button every one second
void ThePlayer::shuffle() {
    updateCount++;
    // only do something every 3 seconds, not every second
    if (updateCount % 3 != 0) return;
    
    // 只有启用时才进行随机切换
    if (!this->isShuffleEnabled) return;

    // change the image on a random button
    if (buttons->size() > 0 && infos->size() > 0) {
        int r = rand() % buttons->size();
        // if the button is not the one that's playing, change it
        TheButton* b = (*buttons)[r];
        if (b->info != NULL && b->info != this->currentVideo) {
            // get a random TheButtonInfo
            TheButtonInfo* newInfo = (*infos)[rand() % infos->size()];
            b->init(newInfo);
        }
    }
}

void ThePlayer::playStateChanged (QMediaPlayer::State ms) {
    switch (ms) {
        case QMediaPlayer::State::StoppedState:
            play(); // starting playing again...
            break;
    default:
        break;
    }
}

// 媒体状态变化处理
void ThePlayer::mediaStatusChanged(QMediaPlayer::MediaStatus status) {
    // 当媒体播放结束时
    if (status == QMediaPlayer::EndOfMedia) {
        switch (this->currentMode) {
            case Loop:
                // 循环播放当前视频
                setPosition(0);
                play();
                break;
            case Shuffle:
            case Normal:
                // 正常播放模式下播放下一个视频
                playNext();
                break;
        }
    }
}

void ThePlayer::jumpTo (TheButtonInfo* button) {
    if (!button) return;
    
    // 保存当前播放的视频
    this->currentVideo = button;
    
    setMedia(*button->url);
    play();
    
    // highlight the button
    for (TheButton* b : *buttons) {
        if (b->info == button) {
            b->setStyleSheet("border: 2px solid blue; background-color: #e0e0ff;");
        } else {
            b->setStyleSheet("");
        }
    }
}

// 播放下一个视频
void ThePlayer::playNext() {
    if (infos->size() == 0) return;
    
    if (this->currentMode == Shuffle) {
        // 随机播放模式
        int randomIndex = rand() % infos->size();
        jumpTo((*infos)[randomIndex]);
    } else {
        // 顺序播放模式
        if (this->currentVideo) {
            // 查找当前视频在列表中的索引
            for (size_t i = 0; i < infos->size(); i++) {
                if ((*infos)[i] == this->currentVideo) {
                    // 移动到下一个，如果是最后一个则回到第一个
                    size_t nextIndex = (i + 1) % infos->size();
                    jumpTo((*infos)[nextIndex]);
                    return;
                }
            }
        } else if (infos->size() > 0) {
            // 如果没有当前视频，播放第一个
            jumpTo((*infos)[0]);
        }
    }
}

// 播放上一个视频
void ThePlayer::playPrevious() {
    if (infos->size() == 0) return;
    
    if (this->currentMode == Shuffle) {
        // 随机播放模式
        int randomIndex = rand() % infos->size();
        jumpTo((*infos)[randomIndex]);
    } else {
        // 顺序播放模式
        if (this->currentVideo) {
            // 查找当前视频在列表中的索引
            for (size_t i = 0; i < infos->size(); i++) {
                if ((*infos)[i] == this->currentVideo) {
                    // 移动到上一个，如果是第一个则到最后一个
                    size_t prevIndex = (i > 0) ? i - 1 : infos->size() - 1;
                    jumpTo((*infos)[prevIndex]);
                    return;
                }
            }
        } else if (infos->size() > 0) {
            // 如果没有当前视频，播放最后一个
            jumpTo((*infos)[infos->size() - 1]);
        }
    }
}