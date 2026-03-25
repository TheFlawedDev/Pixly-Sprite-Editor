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
#include <vector>

using std::vector;

Animation::Animation(QString filepath, QString baseFilepath, QLabel *targetLabel, int frames, int duration, float scaleFactor, QObject *parent) {
    this->filepath = filepath;
    this->baseFilepath = baseFilepath;
    this->scaleFactor = scaleFactor;
    // QPixmap* rawSheet = new QPixmap(filepath);
    this->frames = frames;
    this->duration = duration;
    loadSpriteSheetFromFiles();
    // frameWidth = rawSheet->width() * scaleFactor / frames;
    // frameHeight = rawSheet->height() * scaleFactor;
    // spriteSheet = new QPixmap(rawSheet->scaled(rawSheet->width() * scaleFactor,
    //                                            rawSheet->height() * scaleFactor,
    //                                            Qt::KeepAspectRatio,
    //                                            Qt::FastTransformation));
    this->targetLabel = targetLabel;
    // QPixmap* rawBase = new QPixmap(baseFilepath);
    // baseSprite = new QPixmap(rawBase->scaled(rawBase->width() * scaleFactor,
    //                                          rawBase->height() * scaleFactor,
    //                                          Qt::KeepAspectRatio,
    //                                          Qt::FastTransformation));
    durations = vector<float>{};
    for (int i = 0; i < frames; i++){
        durations.push_back(duration);
    }
}

Animation::Animation(Animation& oldAnimation){
    this->filepath = oldAnimation.filepath;
    this->baseFilepath = oldAnimation.baseFilepath;
    this->scaleFactor = oldAnimation.scaleFactor;
    this->frames = oldAnimation.frames;
    this->duration = oldAnimation.duration;
    frameWidth = oldAnimation.frameWidth;
    frameHeight = oldAnimation.frameHeight;
    spriteSheet = new QPixmap(oldAnimation.spriteSheet);
    this->targetLabel = oldAnimation.targetLabel;
    baseSprite = new QPixmap(oldAnimation.baseSprite);
    durations = vector<float>(oldAnimation.durations);
}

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
        // Base case resets to static image
        targetLabel->setPixmap(*baseSprite);
    }
}

void Animation::setFrameDuration(float duration, int frameIndex){
    durations[frameIndex] = duration;
}

void Animation::setScaling(float newScalingFactor){
    scaleFactor = newScalingFactor;
    loadSpriteSheetFromFiles();
}

void Animation::insertFrame(int insertAt, float duration = -1f){
    if (duration = -1f) {
        durations.insert(insertAt, this->duration);
    }
    else {
        durations.insert(insertAt, duration);
    }
    frames++;
    loadSpriteSheetFromFiles();
}

void Animation::deleteFrame(int deleteAt){
    durations.erase(deleteAt);
    frames--;
    loadSpriteSheetFromFiles();
}

void Animation::loadSpriteSheetFromFiles(){
    QPixmap* rawSheet = new QPixmap(filepath);
    frameWidth = rawSheet->width() * scaleFactor / frames;
    frameHeight = rawSheet->height() * scaleFactor;
    spriteSheet = new QPixmap(rawSheet->scaled(rawSheet->width() * scaleFactor,
    rawSheet->height() * scaleFactor,
    Qt::KeepAspectRatio,
    Qt::FastTransformation));

    QPixmap* rawBase = new QPixmap(baseFilepath);
    baseSprite = new QPixmap(rawBase->scaled(rawBase->width() * scaleFactor,
                                             rawBase->height() * scaleFactor,
                                             Qt::KeepAspectRatio,
                                             Qt::FastTransformation));
}

