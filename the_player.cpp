#include "the_player.h"
#include <QDebug>
#include <random>
#include <algorithm>
#include <QFileInfo>
#include <QDateTime>

void ThePlayer::setContent(std::vector<TheButton*>* b, std::vector<TheButtonInfo*>* i) {
    buttons = b;
    infos = i;
    if (buttons->size() > 0 && buttons->at(0)->info) {
        jumpTo(buttons->at(0)->info);
    }
    setPlaybackSpeed(Speed1_0x);
}

void ThePlayer::setPlayMode(PlayMode mode) {
    this->currentMode = mode;
}

void ThePlayer::setShuffleEnabled(bool enabled) {
    this->isShuffleEnabled = enabled;
}

void ThePlayer::setPlaybackSpeed(int speed) {
    this->playbackSpeed = speed;
    setPlaybackRate(speed / 100.0);
    qDebug() << "Set playback speed: " << (speed / 100.0) << "x";
}

void ThePlayer::toggleFavorite() {
    if (!currentVideo) return;
    
    auto it = std::find(favorites.begin(), favorites.end(), currentVideo);
    if (it != favorites.end()) {
        favorites.erase(it);
        qDebug() << "Video removed from favorites";
    } else {
        favorites.push_back(currentVideo);
        qDebug() << "Video added to favorites";
    }
}

bool ThePlayer::isFavorite(TheButtonInfo* info) const {
    return std::find(favorites.begin(), favorites.end(), info) != favorites.end();
}

void ThePlayer::playFavorites(bool shuffleMode) {
    if (favorites.empty()) {
        qDebug() << "Favorites list is empty";
        return;
    }
    
    if (shuffleMode) {
        int randomIndex = rand() % favorites.size();
        jumpTo(favorites[randomIndex]);
    } else {
        jumpTo(favorites[0]);
    }
}

QString ThePlayer::getVideoInfo(TheButtonInfo* info) const {
    if (!info || !info->url) return "Invalid video info";
    
    QFileInfo fileInfo(info->url->toLocalFile());
    QString infoStr;
    
    infoStr += "Filename: " + fileInfo.fileName() + "\n";
    infoStr += "Size: " + QString::number(fileInfo.size() / (1024.0 * 1024.0), 'f', 2) + " MB\n";
    infoStr += "Path: " + fileInfo.absoluteFilePath() + "\n";
    infoStr += "Created: " + fileInfo.birthTime().toString() + "\n";
    infoStr += "Favorite: ";
    infoStr += (isFavorite(info) ? "Yes" : "No");
    
    return infoStr;
}

void ThePlayer::addToHistory(TheButtonInfo* info) {
    if (!info) return;
    
    auto it = std::find(history.begin(), history.end(), info);
    if (it != history.end()) {
        history.erase(it);
    }
    
    history.insert(history.begin(), info);
    
    if (history.size() > static_cast<size_t>(maxHistorySize)) {
        history.erase(history.begin() + maxHistorySize, history.end());
    }
}

void ThePlayer::clearHistory() {
    history.clear();
    qDebug() << "History cleared";
}

void ThePlayer::shuffle() {
    updateCount++;
    if (updateCount % 3 != 0) return;
    
    if (!this->isShuffleEnabled) return;

    if (buttons->size() > 0 && infos->size() > 0) {
        int r = rand() % buttons->size();
        TheButton* b = (*buttons)[r];
        if (b->info != NULL && b->info != this->currentVideo) {
            TheButtonInfo* newInfo = (*infos)[rand() % infos->size()];
            b->init(newInfo);
        }
    }
}

void ThePlayer::playStateChanged(QMediaPlayer::State ms) {
    switch (ms) {
        case QMediaPlayer::State::StoppedState:
            play();
            break;
    default:
        break;
    }
}

void ThePlayer::mediaStatusChanged(QMediaPlayer::MediaStatus status) {
    if (status == QMediaPlayer::EndOfMedia) {
        switch (this->currentMode) {
            case Loop:
                setPosition(0);
                play();
                break;
            case Shuffle:
            case Normal:
                playNext();
                break;
        }
    }
}

void ThePlayer::jumpTo(TheButtonInfo* button) {
    if (!button) return;
    
    this->currentVideo = button;
    
    setMedia(QMediaContent(*button->url));
    play();
    
    addToHistory(button);
    
    for (TheButton* b : *buttons) {
        if (b->info == button) {
            QString style = "border: 2px solid blue; background-color: #e0e0ff;";
            if (isFavorite(button)) {
                style += " color: gold;";
            }
            b->setStyleSheet(style);
        } else {
            if (isFavorite(b->info)) {
                b->setStyleSheet("color: gold;");
            } else {
                b->setStyleSheet("");
            }
        }
    }
}

void ThePlayer::playNext() {
    if (infos->size() == 0) return;
    
    if (this->currentMode == Shuffle) {
        int randomIndex = rand() % infos->size();
        jumpTo((*infos)[randomIndex]);
    } else {
        if (this->currentVideo) {
            for (size_t i = 0; i < infos->size(); i++) {
                if ((*infos)[i] == this->currentVideo) {
                    size_t nextIndex = (i + 1) % infos->size();
                    jumpTo((*infos)[nextIndex]);
                    return;
                }
            }
        } else if (infos->size() > 0) {
            jumpTo((*infos)[0]);
        }
    }
}

void ThePlayer::playPrevious() {
    if (infos->size() == 0) return;
    
    if (this->currentMode == Shuffle) {
        int randomIndex = rand() % infos->size();
        jumpTo((*infos)[randomIndex]);
    } else {
        if (this->currentVideo) {
            for (size_t i = 0; i < infos->size(); i++) {
                if ((*infos)[i] == this->currentVideo) {
                    size_t prevIndex = (i > 0) ? i - 1 : infos->size() - 1;
                    jumpTo((*infos)[prevIndex]);
                    return;
                }
            }
        } else if (infos->size() > 0) {
            jumpTo((*infos)[infos->size() - 1]);
        }
    }
}