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

    void handleScrollInput(int scrollAmount);

signals:
    void updateCanvasWidget(QImage image);

    void updateCanvasScale(int scale);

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

    void start();

private:
    QRgb color;
    int canvasWidth;
    int canvasHeight;
    double canvasScale;
    Canvas canvas;
    QList<Canvas> animationFrames; // List of all the frames(Canvas)
    int currentFrameIndex; //

    // Helper method to stitch Canvas together for animation
    void stitchSpriteSheet();
};

#endif // MODEL_H
