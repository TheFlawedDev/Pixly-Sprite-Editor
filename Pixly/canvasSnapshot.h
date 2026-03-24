/*
 * Canvas
 *
 * 3/23/2026
 * Jack Wakefield
 */

#ifndef CANVASSNAPSHOT_H
#define CANVASSNAPSHOT_H

#include <QImage>

class canvasSnapshot
{
public:
    canvasSnapshot(int width = 32, int height = 32);

    canvasSnapshot(canvasSnapshot& toCopy);

    QColor getPixel(int x, int y) const;

    void setPixel(int x, int y, const QColor& rgba);

    const QImage& getCanvasSnapshotData() const;

    void jsonSave();

    void jsonLoad(QString fileName);



private:
    QImage canvasSnapshotData;
};

#endif // CANVASSNAPSHOT_H
