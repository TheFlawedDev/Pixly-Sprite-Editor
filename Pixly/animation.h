/**
 * @brief Represents an individual animation.
 * @date 3/30/2026
 * @author Benjamin Lingwall and Jorge Velazquez
 * Reviewed by: Jack Wakefield
 */

#ifndef ANIMATION_H
#define ANIMATION_H

#include <QObject>
#include <QLabel>
#include <vector>

using std::vector;

class Animation : public QWidget
{
    Q_OBJECT
public:

    /**
     * @brief Constructorfor animation object.
     * @param spriteSheet A Pointer to the QPixmap of the sprite sheet.
     * @param targetLabel The label to display the animation on.
     * @param frameCount The number of frames in the animation.
     * @param duration The duration in milliseconds of each frame.
     * @param scaleFactor The amount to increase the scale the animation by in size.
     * @param parent The QT parent.
     */
    explicit Animation(QPixmap* spriteSheet, QLabel* targetLabel, int frameCount, float duration, float scaleFactor, QWidget* parent);

    /**
     * @brief Deletes the animation by deleting all its QTimer pointers.
     */
    ~Animation();

    /**
     * @brief Runs the animation recursively using QTimers.
     * @param currentFrame The index of the current frame of the animation.
     * @param speedModifier The modifier to reduce the duration by.
     * @param looping Whether to loop the animation indefinitely.
     */
    void animate(int currentFrame, float speedModifier, bool looping);

    /**
     * @brief Sets a single frame's duration in milliseconds.
     * @param duration The time in milliseconds the frame should be set to.
     * @param frameIndex The index of the frame who's duration is to be set.
     */
    void setFrameDuration(float duration, int frameIndex);

    /**
     * @brief Sets a all of the frames' durations in milliseconds.
     * @param duration The time in milliseconds the frames should be set to.
     */
    void setFramesDuration(float duration);

    /**
     * @brief Adds a new frame to the animation.
     * @param insertAt The index the new frame will be at.
     * @param newSpriteSheet A pointer to the QPixmap of the new sprite sheet containing all the frames, including the new one.
     */
    void insertFrame(int insertAt, QPixmap* newSpriteSheet);

    /**
     * @brief Deletes a frame from the animation.
     * @param deleteAt The index of the frame to be deleted.
     * @param newSpriteSheet A pointer to the QPixmap of the new sprite sheet containing the modified animation.
     */
    void deleteFrame(int deleteAt, QPixmap* newSpriteSheet);

    /**
     * @brief Sets the value to scale the animation by and then scales it.
     * @param newScalingFactor The float value to scale the animation by.
     */
    void setScaling(float newScalingFactor);

    /**
     * @brief Stops the animation and displays its base image on its associated label.
     * @remarks Especially useful for stopping looping animations.
     */
    void resetAnimation();

    /**
     * @brief Sets the animations base image.
     * @param baseImage A pointer to the new QPixmap base image.
     */
    void setBaseImage(QPixmap* baseImage);

private:

    /**
     * @brief Helper method to unpack height and width data from a sprite sheet and store it scaled.
     * Also re-scales the base image from the raw base image.
     * @param spriteSheet A pointer to the new QPixmap sprite sheet.
     */
    void loadSpriteSheetFromPixmaps(QPixmap* spriteSheet);

    int baseDuration; // The duration is in milliseconds.

    int frameCount;

    int frameWidth;

    int frameHeight;

    QPixmap* spriteSheet;

    QPixmap* rawSpriteSheet;

    QPixmap* baseImage; // The image to display when not animating.

    QPixmap* rawBaseImage;

    QLabel* targetLabel;

    vector<QTimer*> timers; // Used to keep the timers from being auto-deleted.

    vector<float> durations; // Indexed by frame (eg. index 0 is the duration for the first frame, etc).
    
    float scaleFactor;
};

#endif // ANIMATION_H
