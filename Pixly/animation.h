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


class Animation : public QWidget
{
    Q_OBJECT
public:

    /* @brief Constructor for animation object.
     * @param fileName The name of the sprite sheet png.
     * @param baseFileName The name of the static base image png.
     * @param targetLabel The label to display the animation on.
     * @param frames The number of frames in the animation.
     * @param duration The duration in milliseconds of each frame.
     * @param parent The QT parent.
     */
    explicit Animation(QString filepath, QLabel *targetLabel, int frames, float duration, float scaleFactor, QWidget *parent);

    explicit Animation(QPixmap* spritesheet, QLabel *targetLabel, int frames, float duration, float scaleFactor, QWidget *parent);


    // explicit Animation(Animation& oldAnimation);
    /* @brief Runs the animation recursively using QTimers.
     * @param currentFrame The current frame of the animation.
     * @param speedModifier The modifier to reduce the duration by.
     */
    void animate(int currentFrame, float speedModifier);

    void setFrameDuration(float duration, int frameIndex);

    void insertFrame(int insertAt, QPixmap* newSpriteSheet);

    void deleteFrame(int deleteAt, QPixmap* newSpriteSheet);

    void setScaling(float newScalingFactor);

    ~Animation();

    void resetAnimation();

    void setBaseImage(QPixmap* base);

private:

    void loadSpriteSheetFromFiles();

    void loadSpriteSheetFromPixmaps(QPixmap* spritesheet);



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

    QPixmap* rawSpriteSheet;

    QPixmap* baseImage;

    // The label to display the animation on.
    QLabel* targetLabel;

    // A list of timers for the animation (to keep them in scope).
    vector<QTimer*> timers;

    vector<float> durations;

    QString filepath;
    
    float scaleFactor;

    bool IsFromFile;
public slots:
signals:
};

#endif // ANIMATION_H
