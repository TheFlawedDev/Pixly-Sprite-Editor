/**
 * @brief Workspace A QWidget that contains the display of the canvas.
 * @date 3/29/2026
 * @authors Matthew Knudson, Keaton Voordeckers, and Jack Wakefield
 * Reviewed by: Benjamin Lingwall on 3/30/2026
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
     * @param parent QWidget to display the canvas.
     */
    explicit Workspace(QWidget* parent = nullptr);

public slots:
    /**
     * @brief updateDisplay Updates the display to whatever data is contained in the model.
     * @param canvas QImage to be displayed in the QWidget.
     */
    void updateDisplay(QImage canvas);

signals:
    /**
     * @brief canvasInput Signals the model whenever a mouse interacts with the canvas.
     * @param point Point where the interaction occurred.
     */
    void canvasInput(QPoint point);

    /**
     * @brief scrollInput Signals the model whenever a scroll occurrs within QWidget.
     * @param srollAmount Amount of scroll.
     */
    void scrollInput(int scrollAmount);

    /**
     * @brief action Started Signals the model whenever an action begins.
     */
    void actionStarted();

    /**
     * @brief canvasHover Signals the model when the mouse is hovered over the canvas.
     * @param point Point where the mouse is hovered.
     */
    void canvasHover(QPoint point);

protected:
    /**
     * @brief mousePressEvent Handles left mouse press and begins a canvas action.
     *
     * Emits actionStarted, converts the cursor postion to a coordinates,
     * emits canvasInput, and then activates left-click drawing.
     *
     * @param event A left click, which stores position on canvas.
     */
    void mousePressEvent(QMouseEvent* event) override;

    /**
     * @brief mouseMoveEvent Handles mouse movement and updats canvas interaction.
     *
     * Converts cursor position to canvas coordinates, emits canvasInput during
     * left-click moving, and always emits canvasHover.
     *
     * @param event Position moving on canvas.
     */
    void mouseMoveEvent(QMouseEvent* event) override;

    /**
     * @brief mouseReleaseEvent Handles left mouse release and ends drawing.
     *
     * @param event A left click release, which stores position on canvas.
     */
    void mouseReleaseEvent(QMouseEvent* event) override;

    /**
     * @brief wheelEvent Handles mouse wheel input for zooming.
     * @param event Scroll of mouse wheel.
     */
    void wheelEvent(QWheelEvent* event) override;

    /**
     * @brief paintEvent Renders the workspace and centered display image.
     * @param event Drawing event.
     */
    void paintEvent(QPaintEvent* event) override;

private:
    QImage display;

    bool leftButtonActive;
};

#endif // WORKSPACE_H
