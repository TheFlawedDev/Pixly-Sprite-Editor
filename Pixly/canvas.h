/*
 * Canvas
 *
 * 3/23/2026
 * Jack Wakefield
 */

#ifndef CANVAS_H
#define CANVAS_H

#include <QImage>
//#include "PNGWriter"

class Canvas
{
public:
    /*
     * @brief Construc a new Canvas object.
     * @param width The canvas width.
     * @param height The canvas height.
     */
    Canvas(int width = 32, int height = 32);

    QColor getPixel(int x, int y) const;

    void setPixel(int x, int y, const QColor& rgba);

    const QImage& getCanvasData() const;

    /*
     * @brief Converts the canvas object into a JSON string.
     */
    QString toJson();

private:
    QImage canvasData; // QImage object to retrieve canvas information such as pixel location, pixel color, canvas widht & height .
   // PNGWriter pngWriter;
};

#endif // CANVAS_H
