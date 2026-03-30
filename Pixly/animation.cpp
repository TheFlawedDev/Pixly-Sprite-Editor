/**
 * Authors: Benjamin Lingwall & Jorge Velazquez
 * 3/2026
 *
 * Represents an individual animation.
 *
 */

#include "animation.h"
#include <QLabel>
#include <QTimer>
#include <QObject>
#include <vector>

using std::vector;

Animation::Animation(QPixmap* spritesheet, QLabel *targetLabel, int frames, float duration, float scaleFactor, QWidget *parent = nullptr) : QWidget(parent)
{
    this->scaleFactor = scaleFactor;
    this->frames = frames;
    this->duration = duration;
    this->targetLabel = targetLabel;

    durations = vector<float>{};
    for (int i = 0; i < frames; i++){
        durations.push_back(duration);
    }

    rawBaseImage = new QPixmap(spritesheet->copy(QRect{0, 0, frameWidth, frameHeight}));

    loadSpriteSheetFromPixmaps(spritesheet);

    targetLabel->setPixmap(*baseImage);

}

Animation::~Animation() {
    for (auto timer : timers){
        delete timer;
    }
    timers.clear();
}

void Animation::animate(int currentFrame, float speedModifier, bool looping) {

    if (currentFrame == 0){
        for (auto timer : timers){
            delete timer;
        }
        timers.clear();
    }

    // 1. Calculate where on the sheet the current frame is located
    int xPosition = currentFrame * frameWidth;

    // 2. Define a rectangle to "crop" that specific frame
    QRect cropRect(xPosition, 0, frameWidth, frameHeight);

    // 3. Copy just that rectangle from the main sheet and apply it to the label
    targetLabel->setPixmap(spriteSheet->copy(cropRect));

    // Recursively advances to the next frame using the currentFrame parameter
    if (currentFrame < frames) {
        QTimer* timer = new QTimer(this);
        timer->setSingleShot(true);
        timer->setInterval(durations[currentFrame]*speedModifier);
        connect(timer, &QTimer::timeout, this, [=]() {
            animate(currentFrame+1, speedModifier, looping);
        });
        timers.push_back(timer);
        timer->start();
    }
    else if (looping){
        this->animate(0, speedModifier, true);
    }
    else {
        // Base case resets to first animation frame
        targetLabel->setPixmap(*baseImage);
    }
}

void Animation::resetAnimation(){
    for (auto timer : timers){
        delete timer;
    }
    timers.clear();
    targetLabel->setPixmap(*baseImage);
}

void Animation::setBaseImage(QPixmap* base){
    rawBaseImage = new QPixmap(*base);
    baseImage = new QPixmap(rawBaseImage->scaled(rawBaseImage->width() * scaleFactor,
                                      rawBaseImage->height() * scaleFactor,
                                      Qt::KeepAspectRatio,
                                      Qt::FastTransformation));
    targetLabel->setPixmap(*baseImage);
}

void Animation::setFrameDuration(float duration, int frameIndex){
    durations[frameIndex] = duration;
}

void Animation::setFramesDuration(float duration){
    for (unsigned int i = 0; i < durations.size(); i++){
        durations[i] = duration;
    }
}

void Animation::setScaling(float newScalingFactor){
    scaleFactor = newScalingFactor;
    loadSpriteSheetFromPixmaps(rawSpriteSheet);
    targetLabel->setPixmap(*baseImage);
}

void Animation::insertFrame(int insertAt, QPixmap* newSpriteSheet){
    durations.insert(durations.begin() + insertAt, this->duration);
    frames++;
    loadSpriteSheetFromPixmaps(newSpriteSheet);

}

void Animation::deleteFrame(int deleteAt, QPixmap* newSpriteSheet){
    durations.erase(durations.begin() + deleteAt);
    frames--;
    loadSpriteSheetFromPixmaps(newSpriteSheet);
}

void Animation::loadSpriteSheetFromPixmaps(QPixmap* spritesheet){
    rawSpriteSheet = spritesheet;
    frameWidth = spritesheet->width() * scaleFactor / frames;
    frameHeight = spritesheet->height() * scaleFactor;

    this->spriteSheet = new QPixmap(spritesheet->scaled(spritesheet->width() * scaleFactor,
                                                  spritesheet->height() * scaleFactor,
                                                  Qt::KeepAspectRatio,
                                                  Qt::FastTransformation));

    baseImage = new QPixmap(rawBaseImage->scaled(rawBaseImage->width() * scaleFactor,
                                         rawBaseImage->height() * scaleFactor,
                                         Qt::KeepAspectRatio,
                                         Qt::FastTransformation));
}

