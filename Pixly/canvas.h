/*
 * Canvas
 *
 * 3/24/2026
 * Jorge Velazquez and Jack Wakefield
 */

#ifndef CANVAS_H
#define CANVAS_H

#include <QImage>
#include <QJsonObject>

class Canvas
{
public:
    /*
     * @brief Constructor for a new canvas object.
     * @param width The canvas width.
     * @param height The canvas height.
     */
    Canvas(int width = 32, int height = 32);

    QRgb getPixel(int x, int y) const;

    void setPixel(int x, int y, QRgb color);

    const QImage& getCanvasData() const;

    void setCanvasData(const QImage& otherCanvasData);

    /*
     * @brief Serializes the canvas object into a JSON string.
     */
    QJsonObject toJson() const;

    /*
     * @brief Deserializes a JSON string ints a canvas object.
     */
    void fromJson(const QJsonObject& canvasJson);

private:
    QImage canvasData; // QImage object to retrieve canvas information such as pixel location, pixel color, canvas width & height.
};

#endif // CANVAS_H
