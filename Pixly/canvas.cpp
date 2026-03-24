/*
 * 3/23/2026
 * Jack Wakefield
 */

#include "canvas.h"
//#include "PNGWriter"
#include <QJsonObject>
#include <QString>
#include <QDebug>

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

QString Canvas::toJson() {
    QJsonObject spriteJson;
    int width = canvasData.width();
    int height = canvasData.height();

    spriteJson["width"]= width;
    spriteJson["height"]= height;

    // Retrieves individual pixel color & adds thenm to JSON srting.
    for (int h = 0; h < height; h++){
        for (int w = 0; w < width; w++){
            QColor color = canvasData.pixelColor(w,h); // stores the color at coordinates (w,h).
            // setting the colors integer RBGA values to string format. i.e., "R,G,B,A"
            QString colorKey = QString::number(color.red()) + "," + QString::number(color.green()) + "," + QString::number(color.blue()) + "," + QString::number(color.alpha());
            //TODO: create a list of arrays (size 2) that will hold the values for each key. Repeated keys can then store different coordinates for the same color.

            qDebug() << "RBGA value of current pixel: "<< colorKey; // prints the color at coordinate (w,h)
        }
    }
    return "";
}