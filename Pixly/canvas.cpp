/*
 * 3/24/2026
 * Jorge Velazquez and Jack Wakefield
 */

#include "canvas.h"
#include <QJsonArray>
#include <QMouseEvent>
#include <QPainter>
#include <iostream>

canvas::canvas(QWidget *parent, int width, int height)
    : QWidget(parent), canvasData(width, height, QImage::Format_ARGB32)
{
    canvasData.fill(Qt::transparent);

    modified = false;
    painting = false;
    paintWidth = 1;
    paintColor = Qt::black;

    spritePixelSize = 20;
    resize(width * spritePixelSize, height * spritePixelSize);
    setMinimumSize(width * spritePixelSize, height * spritePixelSize);
}

QRgb canvas::getPixel(int x, int y) const
{
    return canvasData.pixel(x, y);
}

void canvas::setPixel(int x, int y, const QRgb color)
{
    canvasData.setPixel(x, y, color);
}

void canvas::setPaintColor(const QColor &newColor)
{
    paintColor = newColor;
}

void canvas::setPaintWidth(int newWidth)
{
    paintWidth = newWidth;
}

void canvas::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton){
        int x = event->position().toPoint().x() / spritePixelSize;
        int y = event->position().toPoint().y() / spritePixelSize;

        lastPoint = QPoint(x, y);
        painting = true;
    }

    std::cout<<"drawing"<<std::endl;
}

void canvas::mouseMoveEvent(QMouseEvent *event)
{
    if (((event->buttons() & Qt::LeftButton) && painting)){
        int x = event->position().toPoint().x() / spritePixelSize;
        int y = event->position().toPoint().y() / spritePixelSize;

        paintLine(QPoint(x,y));
    }
}

void canvas::mouseReleaseEvent(QMouseEvent *event)
{
    if ((event->button() == Qt::LeftButton && painting)){
        int x = event->position().toPoint().x() / spritePixelSize;
        int y = event->position().toPoint().y() / spritePixelSize;

        paintLine(QPoint(x,y));
        painting = false;
    }

    std::cout<<"done"<<std::endl;
}

void canvas::paintLine(const QPoint &endPoint)
{
    QPainter painter(&canvasData);
    painter.setPen(QPen(paintColor, paintWidth));
    painter.drawLine(lastPoint, endPoint);

    modified = true;
    lastPoint = endPoint;
    update();
}

void canvas::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.fillRect(rect(), Qt::white);

    for(int y = 0; y < canvasData.height(); y++){

        for(int x = 0; x < canvasData.width(); x++){

            QColor color = QColor::fromRgba(canvasData.pixel(x, y));
            painter.fillRect(x * spritePixelSize, y * spritePixelSize, spritePixelSize, spritePixelSize, color);
        }
    }
}

const QImage& canvas::getCanvasData() const
{
    return canvasData;
}

void canvas::setCanvasData(const QImage& otherCanvasData)
{
    canvasData = otherCanvasData;
}

QJsonObject canvas::toJson() const
{
    int width = canvasData.width();
    int height = canvasData.height();

    QJsonObject canvasJson;
    canvasJson["width"] = width;
    canvasJson["height"] = height;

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

void canvas::fromJson(const QJsonObject& canvasJson)
{
    int width = canvasJson["width"].toInt();
    int height = canvasJson["height"].toInt();

    QImage canvasDataFromJson(width, height, QImage::Format_ARGB32);

    QJsonArray rows = canvasJson["pixels"].toArray();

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

    canvasData = canvasDataFromJson;
}
