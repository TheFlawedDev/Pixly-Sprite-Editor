/*
 * Model
 *
 * 3/24/2026
 * Jorge Velazquez and Jack Wakefield
 */

#ifndef MODEL_H
#define MODEL_H

#include "canvas.h"
// #include "canvaswidget.h"
#include <string>
#include <QObject>
#include <QPixmap>
#include <stack>

class Model : public QObject
{
    Q_OBJECT

public slots:
    /*
     * @brief Creates a new working Canvas.
     */
    void addFrame();

    /*
     *
     */
    void colorButtonHandle();

    void handleCanvasUpdated(QImage newCanvasData);

    void handleUndoPressed();

    void handleRedoPressed();

    // void handleUpdateRedoStack(QImage newCanvasData);

signals:
    /*
     * @brief Signals to View a sprite sheet update, allowing
     * animation to be updated with the current canvas.
     *
     * @param QPixmap The update sprite sheet.
     */
    void spriteSheetUpdated(QPixmap spriteSheet);

    /*
     *
     */
    void colorSelectedSignal(const QColor& color);

    void updateCanvas(QImage newCanvasData);

    // void undoCanvas(QImage newCanvasData);

    // void redoCanvas(QImage newCanvasData);

public:
    explicit Model(QObject* parent = nullptr);

    bool saveSspFile(std::string fileName) const;

    bool loadSspFile(std::string fileName);

private:
    int canvasWidth;
    int canvasHeight;
    int canvasScale;
    Canvas canvas;
    // QList<QImage> animationFrames;
    QList<Canvas> animationFrames; // List of all the frames(Canvas)
    int currentFrameIndex; //

    // Helper method to stitch Canvas together for animation
    void stitchSpriteSheet();

    std::stack<QImage> undoStack;
    std::stack<QImage> redoStack;
};

#endif // MODEL_H
