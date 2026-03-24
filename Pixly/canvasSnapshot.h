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

    std::vector<unsigned char> getPixels(std::vector <int[2]>);

    void setPixel(int x, int y, const QColor& rgba);

    void setPixels(std::vector <int[2]> selection,std::vector<unsigned char>);

    const QImage& getCanvasSnapshotData() const;

    void jsonSave();

    void jsonLoad(QString fileName);

    //wth is the stupid file library again. ugh.


private:
    QImage canvasSnapshotData;
};

#endif // CANVASSNAPSHOT_H
