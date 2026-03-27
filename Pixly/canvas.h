/*
 * Canvas class that represents a canvas holding a sprites pixel information (RGBA values).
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
     * @brief Constructor for a new canvas.
     * @param width Width of the canvas.
     * @param height Height of the canvas.
     */
    Canvas(int width = 32, int height = 32);

    /*
     * @brief Gets the pixel at a specified point.
     * @param x Horizontal position in the canvas.
     * @param y Vertical position in the canvas.
     * @return RGBA value of the point.
     */
    QRgb getPixel(int x, int y) const;

    /*
     * @brief Sets the pixel at a specified point.
     * @param x Horizontal position in the canvas.
     * @param y Vertical position in the canvas.
     * @param color RGBA value to set the pixel.
     */
    void setPixel(int x, int y, QRgb color);

    /*
     * @brief Serializes the canvas object into a JSON object.
     * @return JSON object representation of the canvas.
     */
    QJsonObject toJson() const;

    /*
     * @brief Deserializes a JSON string into a canvas object.
     * @param canvasJson JSON object to be deserialized.
     * @return Canvas from the JSON object.
     */
    static Canvas fromJson(const QJsonObject& canvasJson);

    /*
     * @brief Getter method
     * @return QImage The full drawing.
     */
    const QImage& getImage() const;

    void setImage(const QImage& newCanvas);

    int getHeight();
    
    int getWidth();

private:
    QImage canvasData;
};

#endif // CANVAS_H
