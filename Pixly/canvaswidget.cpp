/*
 * 3/24/2026
 * Jorge Velazquez and Jack Wakefield
 */

#include "canvaswidget.h"
#include <QJsonArray>
#include <QMouseEvent>
#include <QPainter>
#include <iostream>

CanvasWidget::CanvasWidget(QWidget *parent, int width, int height)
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

QRgb CanvasWidget::getPixel(int x, int y) const
{
    return canvasData.pixel(x, y);
}

void CanvasWidget::setPixel(int x, int y, const QRgb color)
{
    canvasData.setPixel(x, y, color);
}

void CanvasWidget::setPaintColor(const QColor &newColor)
{
    paintColor = newColor;
}

void CanvasWidget::setPaintWidth(int newWidth)
{
    paintWidth = newWidth;
}

void CanvasWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton){
        int x = event->position().toPoint().x() / spritePixelSize;
        int y = event->position().toPoint().y() / spritePixelSize;

        lastPoint = QPoint(x, y);
        painting = true;
    }

    std::cout<<"drawing"<<std::endl;

    emit updatedCanvas(canvasData);
}

void CanvasWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (((event->buttons() & Qt::LeftButton) && painting)){
        int x = event->position().toPoint().x() / spritePixelSize;
        int y = event->position().toPoint().y() / spritePixelSize;

        paintLine(QPoint(x,y));
    }
}

void CanvasWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if ((event->button() == Qt::LeftButton && painting)){
        int x = event->position().toPoint().x() / spritePixelSize;
        int y = event->position().toPoint().y() / spritePixelSize;

        paintLine(QPoint(x,y));
        painting = false;
    }

    std::cout<<"done"<<std::endl;

    // emit updatedCanvas(canvasData);
}

void CanvasWidget::paintLine(const QPoint &endPoint)
{
    QPainter painter(&canvasData);
    painter.setPen(QPen(paintColor, paintWidth));
    painter.drawLine(lastPoint, endPoint);

    modified = true;
    lastPoint = endPoint;
    update();
}

void CanvasWidget::paintEvent(QPaintEvent *event)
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

const QImage& CanvasWidget::getCanvasData() const
{
    return canvasData;
}

void CanvasWidget::setCanvasData(const QImage& otherCanvasData)
{
    canvasData = otherCanvasData;
    update();
}

// void CanvasWidget::undoCanvas(const QImage& otherCanvasData) {
//     std::cout<<"canvas undon"<<std::endl;
//     //send current canvas for redo stack
//     emit updateRedoStack(otherCanvasData);

//     setCanvasData(otherCanvasData);
// }

// void CanvasWidget::redoCanvas(const QImage& otherCanvasData) {
//     std::cout<<"canvas redon"<<std::endl;
//     setCanvasData(otherCanvasData);
// }


QJsonObject CanvasWidget::toJson() const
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

void CanvasWidget::fromJson(const QJsonObject& canvasJson)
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
