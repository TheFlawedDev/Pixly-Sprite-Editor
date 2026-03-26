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

class Model : public QObject
{
    Q_OBJECT

public slots:
    void handleInput(QPoint point);
    /*
     * @brief Creates a new working Canvas.
     */
    void addFrame();

    /*
     *
     */
    void colorButtonHandle();
    /*
     * @brief Updates canvas interacted by model.
     */
    void updateCanvas(int index);

    void handleAction(QImage oldCanvasData);

    void handleUndoPressed();

    void handleRedoPressed();

signals:
    void updateCanvasWidget(QImage image);

    /*
     * @brief Signals to View a sprite sheet update, allowing
     * animation to be updated with the current canvas.
     *
     * @param QPixmap The updated sprite sheet.
     */
    void spriteSheetUpdated(QPixmap spriteSheet);

    /*
     * @brief Signals the View that a new frame was added successfully.
     *
     * @param index The index of the frame in model.
     */
    void frameAdded(int index);

    /*
     *
     */
    void colorSelectedSignal(const QColor& color);

public:
    explicit Model(QObject* parent = nullptr);

    bool saveSspFile(std::string fileName) const;

    bool loadSspFile(std::string fileName);

private:
    QRgb color;
    int canvasWidth;
    int canvasHeight;
    int canvasScale;
    Canvas canvas;
    QList<Canvas> animationFrames; // List of all the frames(Canvas)
    int currentFrameIndex;
    QStack<QImage> undoStack;
    QStack<QImage> redoStack;

    // Helper method to stitch Canvas together for animation
    void stitchSpriteSheet();
};

#endif // MODEL_H
