/*
 * Canvas
 *
 * 3/24/2026
 * Jorge Velazquez and Jack Wakefield
 */

#ifndef CANVASWIDGET_H
#define CANVASWIDGET_H

#include <QImage>
#include <QJsonObject>
#include <QWidget>

class CanvasWidget : public QWidget
{
    Q_OBJECT

public:
    /*
     * @brief Constructor for a new canvas object.
     * @param width The canvas width.
     * @param height The canvas height.
     */
    CanvasWidget(QWidget *parent = nullptr, int width = 32, int height = 32);

    QRgb getPixel(int x, int y) const;

    void setPixel(int x, int y, QRgb color);

    const QImage& getCanvasData() const;

    // void setCanvasData(const QImage& otherCanvasData); made slot instead?

    /*
     * @brief Serializes the canvas object into a JSON string.
     */
    QJsonObject toJson() const;

    /*
     * @brief Deserializes a JSON string ints a canvas object.
     */
    void fromJson(const QJsonObject& canvasJson);

    /*
     *
     *
     *
     */
    void setPaintColor(const QColor &newColor);

    /*
     *
     *
     *
     */
    void setPaintWidth(int newWidth);

protected:

    /*
     *
     *
     *
     */
    void mousePressEvent(QMouseEvent *event);

    /*
     *
     *
     *
     */
    void mouseMoveEvent(QMouseEvent *event);

    /*
     *
     *
     *
     */
    void mouseReleaseEvent(QMouseEvent *event);

    /*
     *
     *
     *
     */
    void paintEvent(QPaintEvent *event);

private:

    /*
     *
     *
     *
     */
    void paintLine(const QPoint &endPoint);

    QImage canvasData; // QImage object to retrieve canvas information such as pixel location, pixel color, canvas width & height.

    bool modified; // A boolean representing if the canvas has been modified.

    bool painting; // A boolean representing if drawing is currently taking place.

    int paintWidth;

    QColor paintColor;

    QPoint lastPoint;

    int spritePixelSize;

signals:
    void updatedCanvas(const QImage& otherCanvasData);

    // void updateRedoStack(const QImage& otherCanvasData);

public slots:
    // void undoCanvas(const QImage& otherCanvasData);

    // void redoCanvas(const QImage& otherCanvasData);

    void setCanvasData(const QImage& otherCanvasData);

};

#endif // CANVASWIDGET_H
