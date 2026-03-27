/*
 * 3/26/2026
 * Keaton Voordeckers and Jack Wakefield
 */

#include "workspace.h"
#include <QMouseEvent>
#include <QPainter>
#include <math.h>
#include <iostream>

void Workspace::updateDisplay(QImage canvas)
{
    display = canvas; // TODO: tied to widget size

    update();
}

void Workspace::handleUpdateCanvasScale(int scale)
{
    canvasScale = scale;

    update();
}

Workspace::Workspace(QWidget *parent)
    : QWidget(parent)
{}

void Workspace::setPaintColor(const QColor &newColor)
{
    paintColor = newColor;
}

// void Workspace::setPaintWidth(int newWidth)
// {
//     paintWidth = newWidth;
// }

void Workspace::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton)
    {
        emit actionStarted();

        QPoint point = event->position().toPoint();

        int x = (point.x() - (width() - display.width()) / 2);
        int y = (point.y() - (height() - display.height()) / 2);

        emit canvasInput(QPoint(x, y));
        leftButtonActive = true;
    }
}

void Workspace::mouseMoveEvent(QMouseEvent* event)
{
    if (((event->buttons() & Qt::LeftButton) && leftButtonActive))
    {
        QPoint point = event->position().toPoint();

        int x = (point.x() - (width() - display.width()) / 2);
        int y = (point.y() - (height() - display.height()) / 2);

        emit canvasInput(QPoint(x, y));
    }
}

void Workspace::mouseReleaseEvent(QMouseEvent* event)
{
    if ((event->button() == Qt::LeftButton && leftButtonActive))
    {
        leftButtonActive = false;
    }
}

void Workspace::wheelEvent(QWheelEvent* event)
{
    emit scrollInput(event->angleDelta().y());
}

void Workspace::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);

    painter.setBrush(QBrush(Qt::darkGray, Qt::SolidPattern));
    painter.drawRect(QRect((width() - display.width()) / 2, (height() - display.height()) / 2, display.width(), display.height()));

    int tileSize = 8 * canvasScale;

    // for (int y = 0; y < display.height(); y += tileSize)
    // {
    //     for (int x = 0; x < display.width(); x += tileSize)
    //     {
    //         if (((x / tileSize) + (y / tileSize)) % 2)
    //         {
    //             painter.fillRect((width() - display.width()) / 2 + x, (height() - display.height()) / 2 + y, tileSize, tileSize, Qt::lightGray);
    //         }
    //     }
    // }

    painter.setBrush(QBrush(Qt::NoBrush));
    painter.drawRect(QRect((width() - display.width()) / 2, (height() - display.height()) / 2, display.width(), display.height()));

    painter.drawImage(QPoint((width() - display.width()) / 2, (height() - display.height()) / 2), display);
}
