/*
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

Animation::Animation(QString filepath, QLabel *targetLabel, int frames, float duration, float scaleFactor, QWidget *parent = nullptr) : QWidget(parent) {
    IsFromFile = true;
    this->filepath = filepath;
    this->scaleFactor = scaleFactor;
    this->frames = frames;
    this->duration = duration;
    loadSpriteSheetFromFiles();
    this->targetLabel = targetLabel;
    durations = vector<float>{};
    for (int i = 0; i < frames; i++){
        durations.push_back(duration);
    }
    baseImage = new QPixmap(spriteSheet->copy(QRect{0, 0, frameWidth, frameHeight}));
}

Animation::Animation(QPixmap* spritesheet, QLabel *targetLabel, int frames, float duration, float scaleFactor, QWidget *parent = nullptr) : QWidget(parent)
{
    // loadSpriteSheetFromPixmaps(spritesheet);

    IsFromFile = false;
    this->scaleFactor = scaleFactor;
    this->frames = frames;
    this->duration = duration;
    // loadSpriteSheetFromFiles();
    this->targetLabel = targetLabel;
    loadSpriteSheetFromPixmaps(spritesheet);

    durations = vector<float>{};
    for (int i = 0; i < frames; i++){
        durations.push_back(duration);
    }

    baseImage = new QPixmap(spriteSheet->copy(QRect{0, 0, frameWidth, frameHeight}));
}
// Animation::Animation(Animation& oldAnimation) : QObject(oldAnimation.parent()){
//     IsFromFile = oldAnimation.IsFromFile;
//     this->filepath = oldAnimation.filepath;
//     this->scaleFactor = oldAnimation.scaleFactor;
//     this->frames = oldAnimation.frames;
//     this->duration = oldAnimation.duration;
//     loadSpriteSheetFromFiles();
//     this->targetLabel = oldAnimation.targetLabel;
//     durations = vector<float>(oldAnimation.durations);
// }

Animation::~Animation() {
    for (auto timer : timers){
        delete timer;
    }
    timers.clear();
}

void Animation::animate(int currentFrame, float speedModifier) {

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
            animate(currentFrame+1, speedModifier);
        });
        timers.push_back(timer);
        timer->start();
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
}

void Animation::setBaseImage(QPixmap* base){
    baseImage = new QPixmap(base->scaled(base->width() * scaleFactor,
                                      base->height() * scaleFactor,
                                      Qt::KeepAspectRatio,
                                      Qt::FastTransformation));
}

void Animation::setFrameDuration(float duration, int frameIndex){
    durations[frameIndex] = duration;
}

void Animation::setScaling(float newScalingFactor){
    scaleFactor = newScalingFactor;
    loadSpriteSheetFromPixmaps(rawSpriteSheet);
}

void Animation::insertFrame(int insertAt, QPixmap* newSpriteSheet = nullptr){
    durations.insert(durations.begin() + insertAt, this->duration);
    frames++;
    if (IsFromFile){
        loadSpriteSheetFromFiles();
    }
    else {
        loadSpriteSheetFromPixmaps(newSpriteSheet);
    }

}

void Animation::deleteFrame(int deleteAt, QPixmap* newSpriteSheet = nullptr){
    durations.erase(durations.begin() + deleteAt);
    frames--;
    if (IsFromFile){
        loadSpriteSheetFromFiles();
    }
    else {
        loadSpriteSheetFromPixmaps(newSpriteSheet);
    }
}

void Animation::loadSpriteSheetFromPixmaps(QPixmap* spritesheet){
    rawSpriteSheet = spritesheet;
    frameWidth = spritesheet->width() * scaleFactor / frames;
    frameHeight = spritesheet->height() * scaleFactor;

    this->spriteSheet = new QPixmap(spritesheet->scaled(spritesheet->width() * scaleFactor,
                                                  spritesheet->height() * scaleFactor,
                                                  Qt::KeepAspectRatio,
                                                  Qt::FastTransformation));
}

void Animation::loadSpriteSheetFromFiles(){
    QPixmap* rawSheet = new QPixmap(filepath);
    rawSpriteSheet = new QPixmap(*rawSpriteSheet);
    frameWidth = rawSheet->width() * scaleFactor / frames;
    frameHeight = rawSheet->height() * scaleFactor;
    spriteSheet = new QPixmap(rawSheet->scaled(rawSheet->width() * scaleFactor,
    rawSheet->height() * scaleFactor,
    Qt::KeepAspectRatio,
    Qt::FastTransformation));
}

