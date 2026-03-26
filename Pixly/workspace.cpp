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
        QPoint point = event->position().toPoint();

        int x = point.x() / 20; // TODO: hard coded
        int y = point.y() / 20; // TODO: hard coded

        emit canvasInput(QPoint(x, y));

        leftButtonActive = true;
    }
    // save start of canvas emit
    std::cout<<"start drawing"<<std::endl;
    emit actionPerformed(display);
}

void Workspace::mouseMoveEvent(QMouseEvent* event)
{
    if (((event->buttons() & Qt::LeftButton) && leftButtonActive))
    {
        QPoint point = event->position().toPoint();

        int x = point.x() / 20; // TODO: hard coded
        int y = point.y() / 20; // TODO: hard coded

        emit canvasInput(QPoint(x, y));
    }
}

void Workspace::mouseReleaseEvent(QMouseEvent* event)
{
    if ((event->button() == Qt::LeftButton && leftButtonActive))
    {
        leftButtonActive = false;
    }

    std::cout<<"stop drawing"<<std::endl;
}

void Workspace::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);

    painter.drawRect(QRect(width() - display.width(), height() - display.height(), display.width(), display.height()));
    painter.drawImage(QPoint((width() - display.width()) / 2, (height() - display.height())) / 2, display);
}

void Workspace::resizeEvent(QResizeEvent* event)
{
    // TODO: canvas scale??
}
