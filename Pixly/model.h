/*
 * Model
 *
 * 3/24/2026
 * Jorge Velazquez and Jack Wakefield
 */

#ifndef MODEL_H
#define MODEL_H

#include "canvas.h"
#include <string>
#include <QObject>
#include <QPixmap>
#include <QStack>
#include <QColorDialog>

class Model : public QObject
{
    Q_OBJECT

public slots:
    void handleInput(QPoint point);

    void handleHover(QPoint point);

    void handleScrollInput(int scrollAmount);

    /*
     * @brief Creates a new working Canvas.
     */
    void addFrame();

    /*
     * @brief Handles the changing of colors via the color button.
     */
    void colorButtonHandle();

    /*
     *
     */
    void eyedropperButtonHandle();

    /*
     * @brief Updates canvas interacted by model.
     */
    void updateCanvas(int index);
    /*
     * @brief Updates tool to the burn tool.
     */
    void burnButtonHandle();

    /*
     * @brief Updates tool to the dodge tool.
     */
    void dodgeButtonHandle();

    /*
     * @brief Updates slider slide.
     */
    void dodgeBurnSliderHandle(int size);

    void onFillToggle();

    void onBrushToggle();

    void onEraseToggle();

    /*
     * @brief Removes the canvas in the list.
     */
    void deleteCurrentFrame();

    void handleAction();

    void handleUndoPressed();

    void handleRedoPressed();

    void toggleTileMode();

    void saveSspFile(QString fileName) const;

    void loadSspFile(QString fileName);
    
    void handleWidthInput(int width);

    void handleHeightInput(int height);

    void handleSetup();

signals:
    void updateCanvasWidget(QImage image);

    void updateAnimationBase(QPixmap baseImage);

    /*
     * @brief Signals to View a sprite sheet update, allowing
     * animation to be updated with the current canvas.
     *
     * @param QPixmap The updated sprite sheet.
     */
    void spriteSheetUpdated(QPixmap spriteSheet, int frameCount);

    /*
     * @brief Signals the View that a new frame was added successfully.
     *
     * @param index The index of the frame in model.
     */
    void frameListUpdated(int totalFrames, int activeIndex);

    /*
     *
     */
    void colorSelectedSignal(QColor& color);


    void setupIncomplete();

    void setupComplete();

public:
    enum Brush {PAINT, ERASE, FILL, BURN, DODGE, EYEDROPPER};

    explicit Model(QObject* parent = nullptr);

    void startSetup();

    QString getSpriteName();

private:
    QRgb color;
    int canvasWidth;
    int canvasHeight;
    double canvasScale;
    QColorDialog colorPicker;
    Canvas canvas;
    QList<Canvas> animationFrames; // List of all the frames(Canvas)
    int currentFrameIndex;
    QStack<QImage> undoStack;
    QStack<QImage> redoStack;
    bool fill;
    Brush curBrush;
    int burnDodgeAmount;

    bool tiledMode;
    QString spriteName;
    bool widthValid;
    bool heightValid;

    // Helper method to stitch Canvas together for animation
    void stitchSpriteSheet();

    void displayCanvas(const QImage& canvasData);
};

#endif // MODEL_H
