/**
 * @brief Canvas implementation
 * @date 3/24/2026
 * @author Matthew Knudson, Jorge Velazquez, Jack Wakefield
 * Reviewed by: Keaton Voordeckers
 */

#include "canvas.h"
#include <QJsonArray>

Canvas::Canvas(int width, int height)
    : canvasData(width, height, QImage::Format_ARGB32)
{
    canvasData.fill(Qt::transparent);
}

QRgb Canvas::getPixel(int x, int y) const
{
    return canvasData.pixel(x, y);
}

void Canvas::setPixel(int x, int y, const QRgb color)
{
    if (x >= 0 && x < canvasData.width() && y >= 0 && y < canvasData.height())
    {
        canvasData.setPixel(x, y, color);
    }
}

const QImage& Canvas::getImage() const
{
    return canvasData;
}

void Canvas::setImage(const QImage& newCanvas)
{
    canvasData = newCanvas;
}

int Canvas::getHeight()
{
    return canvasData.height();
}

int Canvas::getWidth()
{
    return canvasData.width();
}

QJsonObject Canvas::toJson(int frames) const
{
    int width = canvasData.width();
    int height = canvasData.height();

    QJsonObject canvasJson;
    canvasJson["width"] = width;
    canvasJson["height"] = height;
    canvasJson["frames"] = frames;

    QJsonArray rows;

    for (int y = 0; y < height; y++)
    {
        QJsonArray row;

        for (int x = 0; x < width; x++)
        {
            QRgb color = canvasData.pixel(x, y);

            QJsonObject pixelJson;
            pixelJson["r"] = qRed(color);
            pixelJson["g"] = qGreen(color);
            pixelJson["b"] = qBlue(color);
            pixelJson["a"] = qAlpha(color);

            row.append(pixelJson);
        }

        rows.append(row);
    }

    canvasJson["canvas"] = rows;

    return canvasJson;
}

Canvas Canvas::fromJson(const QJsonObject& canvasJson)
{
    int width = canvasJson["width"].toInt();
    int height = canvasJson["height"].toInt();

    Canvas canvas(width, height);

    QImage canvasDataFromJson(width, height, QImage::Format_ARGB32);

    QJsonArray rows = canvasJson["canvas"].toArray();

    for (int y = 0; y < height; y++)
    {
        QJsonArray row = rows[y].toArray();

        for (int x = 0; x < width; x++)
        {
            QJsonObject pixelJson = row[x].toObject();
            int r = pixelJson["r"].toInt();
            int g = pixelJson["g"].toInt();
            int b = pixelJson["b"].toInt();
            int a = pixelJson["a"].toInt();

            canvasDataFromJson.setPixel(x, y, qRgba(r, g, b, a));
        }
    }

    canvas.canvasData = canvasDataFromJson;
    return canvas;
}
