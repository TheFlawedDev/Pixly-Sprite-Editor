/*
 * 3/23/2026
 * Jack Wakefield
 */

#include "canvas.h"

Canvas::Canvas(int width, int height)
    : canvasData(width, height, QImage::Format_ARGB32)
{
    canvasData.fill(Qt::transparent);
}

QColor Canvas::getPixel(int x, int y) const
{
    return canvasData.pixelColor(x, y);
}

void Canvas::setPixel(int x, int y, const QColor& rgba)
{
    canvasData.setPixelColor(x, y, rgba);
}

const QImage& Canvas::getCanvasData() const
{
    return canvasData;
}
