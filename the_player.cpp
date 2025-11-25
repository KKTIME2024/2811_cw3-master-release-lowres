//
//
//

#include "the_player.h"
#include <QDebug>
#include <random>
#include <algorithm>
#include <QFileInfo>
#include <QDateTime>

// all buttons have been setup, store pointers here
void ThePlayer::setContent(std::vector<TheButton*>* b, std::vector<TheButtonInfo*>* i) {
    buttons = b;
    infos = i;
    if (buttons->size() > 0 && buttons->at(0)->info) {
        jumpTo(buttons->at(0)->info);
    }
    // 初始化播放速度
    setPlaybackSpeed(Speed1_0x);
}

// 设置播放模式
void ThePlayer::setPlayMode(PlayMode mode) {
    this->currentMode = mode;
}

// 启用或禁用随机切换按钮功能
void ThePlayer::setShuffleEnabled(bool enabled) {
    this->isShuffleEnabled = enabled;
}

// 设置播放速度
void ThePlayer::setPlaybackSpeed(int speed) {
    this->playbackSpeed = speed;
    // Qt的QMediaPlayer从Qt 5.15开始支持setPlaybackRate，这里使用自定义实现
    // 注意：实际应用中可能需要Qt 5.15或更高版本才能支持真正的播放速度控制
    qDebug() << "设置播放速度: " << (speed / 100.0) << "x";
}

// 收藏或取消收藏当前视频
void ThePlayer::toggleFavorite() {
    if (!currentVideo) return;
    
    auto it = std::find(favorites.begin(), favorites.end(), currentVideo);
    if (it != favorites.end()) {
        // 取消收藏
        favorites.erase(it);
        qDebug() << "视频已从收藏夹移除";
    } else {
        // 添加收藏
        favorites.push_back(currentVideo);
        qDebug() << "视频已添加到收藏夹";
    }
}

// 检查视频是否已收藏
bool ThePlayer::isFavorite(TheButtonInfo* info) const {
    return std::find(favorites.begin(), favorites.end(), info) != favorites.end();
}

// 播放收藏夹中的视频
void ThePlayer::playFavorites(bool shuffleMode) {
    if (favorites.empty()) {
        qDebug() << "收藏夹为空";
        return;
    }
    
    if (shuffleMode) {
        // 随机播放收藏的视频
        int randomIndex = rand() % favorites.size();
        jumpTo(favorites[randomIndex]);
    } else {
        // 播放第一个收藏的视频
        jumpTo(favorites[0]);
    }
}

// 查看视频信息
QString ThePlayer::getVideoInfo(TheButtonInfo* info) const {
    if (!info || !info->url) return "无效的视频信息";
    
    QFileInfo fileInfo(info->url->toLocalFile());
    QString infoStr;
    
    infoStr += "文件名: " + fileInfo.fileName() + "\n";
    infoStr += "大小: " + QString::number(fileInfo.size() / (1024.0 * 1024.0), 'f', 2) + " MB\n";
    infoStr += "路径: " + fileInfo.absoluteFilePath() + "\n";
    infoStr += "创建时间: " + fileInfo.created().toString() + "\n";
    infoStr += "是否收藏: ";
    infoStr += (isFavorite(info) ? "是" : "否");
    
    return infoStr;
}

// 添加到播放历史
void ThePlayer::addToHistory(TheButtonInfo* info) {
    if (!info) return;
    
    // 避免重复添加
    auto it = std::find(history.begin(), history.end(), info);
    if (it != history.end()) {
        history.erase(it);
    }
    
    // 添加到历史记录开头
    history.insert(history.begin(), info);
    
    // 限制历史记录大小
    if (history.size() > maxHistorySize) {
        history.erase(history.begin() + maxHistorySize, history.end());
    }
}

// 清空播放历史
void ThePlayer::clearHistory() {
    history.clear();
    qDebug() << "播放历史已清空";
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
    
    // 添加到播放历史
    addToHistory(button);
    
    // highlight the button
    for (TheButton* b : *buttons) {
        if (b->info == button) {
            QString style = "border: 2px solid blue; background-color: #e0e0ff;";
            // 如果是收藏的视频，添加特殊标记
            if (isFavorite(button)) {
                style += " color: gold;";
            }
            b->setStyleSheet(style);
        } else {
            // 如果是收藏的视频，保持收藏标记
            if (isFavorite(b->info)) {
                b->setStyleSheet("color: gold;");
            } else {
                b->setStyleSheet("");
            }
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