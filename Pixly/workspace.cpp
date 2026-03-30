/**
 * @brief Implementation of the workspace class.
 * @date 3/29/2026
 * @author Matthew Knudson, Keaton Voordeckers, and Jack Wakefield
 * Reviewed by: Benjamin Lingwall on 3/30/2026
 */

#include "workspace.h"
#include <QMouseEvent>
#include <QPainter>
#include <math.h>

Workspace::Workspace(QWidget* parent)
    : QWidget(parent)
{
    setMouseTracking(true);
}

void Workspace::updateDisplay(QImage canvas)
{
    display = canvas;

    update();
}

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
    QPoint point = event->position().toPoint();

    int x = (point.x() - (width() - display.width()) / 2);
    int y = (point.y() - (height() - display.height()) / 2);

    if (((event->buttons() & Qt::LeftButton) && leftButtonActive))
    {
        emit canvasInput(QPoint(x, y));
    }

    emit canvasHover(QPoint(x, y));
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

    QPoint point = event->position().toPoint();

    int x = (point.x() - (width() - display.width()) / 2);
    int y = (point.y() - (height() - display.height()) / 2);

    emit canvasHover(QPoint(x, y));
}

void Workspace::paintEvent(QPaintEvent* event)
{
    (void) event;

    QPainter painter(this);

    painter.setBrush(QBrush(Qt::darkGray, Qt::SolidPattern));
    painter.drawRect(QRect((width() - display.width()) / 2, (height() - display.height()) / 2, display.width(), display.height()));

    painter.drawImage(QPoint((width() - display.width()) / 2, (height() - display.height()) / 2), display);
}
