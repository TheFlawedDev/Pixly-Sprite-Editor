/**
 * @brief Represents an individual animation.
 * @date 3/30/2026
 * @author Benjamin Lingwall and Jorge Velazquez
 * Reviewed by: Jack Wakefield
 */

#include <QLabel>
#include <QTimer>
#include <QObject>
#include <vector>
#include "animation.h"

using std::vector;

Animation::Animation(QPixmap* spriteSheet, QLabel* targetLabel, int frameCount, float duration, float scaleFactor, QWidget* parent = nullptr) : QWidget(parent)
{
    this->scaleFactor = scaleFactor;
    this->frameCount = frameCount;
    this->baseDuration = duration;
    this->targetLabel = targetLabel;

    durations = vector<float>{};
    for (int i = 0; i < frameCount; i++)
    {
        durations.push_back(duration);
    }

    rawBaseImage = new QPixmap(spriteSheet->copy(QRect{0, 0, frameWidth, frameHeight}));

    loadSpriteSheetFromPixmaps(spriteSheet);

    targetLabel->setPixmap(*baseImage);

}

Animation::~Animation()
{
    for (auto timer : timers)
    {
        delete timer;
    }
    timers.clear();
}

void Animation::animate(int currentFrame, float speedModifier, bool looping)
{

    // Clean up any animation that is still running.
    if (currentFrame == 0)
    {
        for (auto timer : timers)
        {
            delete timer;
        }
        timers.clear();
    }

    // 1. Calculate where on the sheet the current frame is located.
    int xPosition = currentFrame * frameWidth;

    // 2. Define a rectangle to "crop" that specific frame.
    QRect cropRect(xPosition, 0, frameWidth, frameHeight);

    // 3. Copy just that rectangle from the main sheet and apply it to the label.
    targetLabel->setPixmap(spriteSheet->copy(cropRect));

    // 4. Recursively advances to the next frame using the currentFrame parameter.
    if (currentFrame < frameCount)
    {
        QTimer* timer = new QTimer(this);
        timer->setSingleShot(true);
        timer->setInterval(durations[currentFrame] * speedModifier);
        connect(timer, &QTimer::timeout, this, [=]()
        {
            animate(currentFrame + 1, speedModifier, looping);
        });
        timers.push_back(timer);
        timer->start();
    }
    // Repeats until timers are deleted if set to looping.
    else if (looping)
    {
        this->animate(0, speedModifier, true);
    }
    else
    {
        // Base case: resets to base image.
        targetLabel->setPixmap(*baseImage);
    }
}

void Animation::resetAnimation()
{
    for (auto timer : timers)
    {
        delete timer;
    }
    timers.clear();
    targetLabel->setPixmap(*baseImage);
}

void Animation::setBaseImage(QPixmap* base)
{
    rawBaseImage = new QPixmap(*base);
    baseImage = new QPixmap(rawBaseImage->scaled(rawBaseImage->width() * scaleFactor,
                                      rawBaseImage->height() * scaleFactor,
                                      Qt::KeepAspectRatio,
                                      Qt::FastTransformation));
    targetLabel->setPixmap(*baseImage);
}

void Animation::setFrameDuration(float duration, int frameIndex)
{
    durations[frameIndex] = duration;
}

void Animation::setFramesDuration(float duration)
{
    for (unsigned int i = 0; i < durations.size(); i++)
    {
        durations[i] = duration;
    }
}

void Animation::setScaling(float newScalingFactor)
{
    scaleFactor = newScalingFactor;
    loadSpriteSheetFromPixmaps(rawSpriteSheet);
    targetLabel->setPixmap(*baseImage);
}

void Animation::insertFrame(int insertAt, QPixmap* newSpriteSheet)
{
    durations.insert(durations.begin() + insertAt, this->baseDuration);
    frameCount++;
    loadSpriteSheetFromPixmaps(newSpriteSheet);
}

void Animation::deleteFrame(int deleteAt, QPixmap* newSpriteSheet)
{
    durations.erase(durations.begin() + deleteAt);
    frameCount--;
    loadSpriteSheetFromPixmaps(newSpriteSheet);
}

void Animation::loadSpriteSheetFromPixmaps(QPixmap* spritesheet)
{
    rawSpriteSheet = spritesheet;
    frameWidth = spritesheet->width() * scaleFactor / frameCount;
    frameHeight = spritesheet->height() * scaleFactor;

    this->spriteSheet = new QPixmap(spritesheet->scaled(spritesheet->width() * scaleFactor,
                                                  spritesheet->height() * scaleFactor,
                                                  Qt::KeepAspectRatio,
                                                  Qt::FastTransformation));

    this->baseImage = new QPixmap(rawBaseImage->scaled(rawBaseImage->width() * scaleFactor,
                                         rawBaseImage->height() * scaleFactor,
                                         Qt::KeepAspectRatio,
                                         Qt::FastTransformation));
}

