/*
 * Model
 *
 * 3/24/2026
 * Jorge Velazquez and Jack Wakefield
 */

#ifndef MODEL_H
#define MODEL_H

#include "canvas.h"
#include "canvaswidget.h"
#include <string>
#include <QObject>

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

public:
    explicit Model(QObject* parent = nullptr);

    bool saveSspFile(std::string fileName) const;

    bool loadSspFile(std::string fileName);

private:
    int canvasWidth;
    int canvasHeight;
    int canvasScale;
    CanvasWidget canvas;
    QList<Canvas> animationFrames; // List of all the frames(Canvas)
    int currentFrameIndex; //

    // Helper method to stitch Canvas together for animation
    void stitchSpriteSheet();
};

#endif // MODEL_H
