/*
 * Canvas
 *
 * 3/23/2026
 * Jack Wakefield
 */

#ifndef CANVAS_H
#define CANVAS_H

#include <QImage>

class Canvas
{
public:
    Canvas(int width = 32, int height = 32);

    QColor getPixel(int x, int y) const;

    void setPixel(int x, int y, const QColor& rgba);

    const QImage& getCanvasData() const;

    // String toJson(); TODO

private:
    QImage canvasData;
};

#endif // CANVAS_H
