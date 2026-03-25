/*
 * Authors: Benjamin Lingwall & Jorge Velazquez
 * 3/2026
 *
 * Represents an individual animation.
 *
 */

#ifndef ANIMATION_H
#define ANIMATION_H

#pragma once
#include <QObject>
#include <QLabel>
#include <vector>

using std::vector;


class Animation : public QObject
{
public:

    /* @brief Constructor for animation object.
     * @param fileName The name of the sprite sheet png.
     * @param baseFileName The name of the static base image png.
     * @param targetLabel The label to display the animation on.
     * @param frames The number of frames in the animation.
     * @param duration The duration in milliseconds of each frame.
     * @param parent The QT parent.
     */
    explicit Animation(QString filepath, QString baseFilepath, QLabel *targetLabel, int frames, int duration, float scaleFactor = 4f, QObject *parent = nullptr);

    Animation(Animation& oldAnimation);
    /* @brief Runs the animation recursively using QTimers.
     * @param currentFrame The current frame of the animation.
     * @param speedModifier The modifier to reduce the duration by.
     */
    void animate(int currentFrame = 0, float speedModifier = 1);

    void setFrameDuration(float duration, int frameIndex);

    void insertFrame(int insertAt, float duration = -1f);

    void deleteFrame(int deleteAt);

    void setScaling(float newScalingFactor);

    ~Animation();

private:

    void loadSpriteSheetFromFiles();


    // The duration in milliseconds of each frame.
    int duration;

    // The number of frames in the animation.
    int frames;

    // The width of each frame.
    int frameWidth;

    // The height of each frame.
    int frameHeight;

    // The sprite sheet for the animation.
    QPixmap* spriteSheet;

    // The label to display the animation on.
    QLabel* targetLabel;

    // The static image for the label when not animated.
    QPixmap* baseSprite;

    // A list of timers for the animation (to keep them in scope).
    vector<QTimer*> timers;

    vector<float> durations;

    QString filepath;
    
    QString baseFilepath;

    float scaleFactor;
};

#endif // ANIMATION_H
