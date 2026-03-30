/**
 * @brief Workspace a QWidget that contains the display of the canvas.
 * @date 3/29/2026
 * @authors Matthew Knudson, Keaton Voordeckers, and Jack Wakefield
 * Reviewed by: [Name]
 */

#ifndef WORKSPACE_H
#define WORKSPACE_H

#include <QImage>
#include <QWidget>

class Workspace : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief Workspace Constructor for workspace.
     * @param parent QWidget to display the canvas
     */
    explicit Workspace(QWidget* parent = nullptr);

public slots:
    /**
     * @brief updateDisplay Updates the display to whatever data is contained in the model.
     * @param canvas QImage to be displayed in the QWidget
     */
    void updateDisplay(QImage canvas);

signals:
    /**
     * @brief canvasInput Signals the model whenever a mouse interacts with the canvas.
     * @param point Point where the interaction occurred
     */
    void canvasInput(QPoint point);

    /**
     * @brief scrollInput Signals the model whenever a scroll occurrs within QWidget.
     * @param srollAmount Amount of scroll.
     */
    void scrollInput(int srollAmount);

    /**
     * @brief actionStarted Signals the model whenever an action begins.
     */
    void actionStarted();

    /**
     * @brief canvasHover Signals the model when the mouse is hovered over the canvas.
     * @param point Point where the mouse is hovered
     */
    void canvasHover(QPoint point);

protected:
    void mousePressEvent(QMouseEvent* event) override;

    void mouseMoveEvent(QMouseEvent* event) override;

    void mouseReleaseEvent(QMouseEvent* event) override;

    void wheelEvent(QWheelEvent* event) override;

    void paintEvent(QPaintEvent* event) override;

private:
    QImage display;

    bool leftButtonActive;
};

#endif // WORKSPACE_H
