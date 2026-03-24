/*
 * 3/23/2026
 * Jack Wakefield
 */

#include "canvasSnapshot.h"

canvasSnapshot::canvasSnapshot(int width, int height)
    : canvasSnapshotData(width, height, QImage::Format_ARGB32)
{
    canvasSnapshotData.fill(Qt::transparent);
}

QColor canvasSnapshot::getPixel(int x, int y) const
{
    return canvasSnapshotData.pixelColor(x, y);
}

void canvasSnapshot::setPixel(int x, int y, const QColor& rgba)
{
    canvasSnapshotData.setPixelColor(x, y, rgba);
}

const QImage& canvasSnapshot::getCanvasSnapshotData() const
{
    return canvasSnapshotData;
}
