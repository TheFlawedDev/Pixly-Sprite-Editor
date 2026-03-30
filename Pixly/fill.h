/**
 * @brief Class that can be used to fill a section of the canvas.
 * @date 3/26/2026
 * @author Benjamin Lingwall
 * Reviewed by: Matthew Knudson
 */

#ifndef FILL_H
#define FILL_H
#include <QRgb>
#include <vector>
#include "canvas.h"

using std::vector, std::find;

class Fill
{
public:

    /**
     * @brief Constructor for Fill object.
     * @param height The height of the sprite.
     * @param width The width fo the sprite.
     * @param color The color to fill with.
     */
    Fill(int height, int width, QRgb color);

    /**
     * @brief Sets the color to fill with..
     * @param color The new color to fill with.
     */
    void setFillColor(QRgb color);

    /**
     * @brief Fills the contiguous patch of color at the given point on the canvas with another color.
     * @param x The height of the sprite.
     * @param y The width fo the sprite.
     * @param canvas The canvas to fill.
     */
    void fill(int x, int y, Canvas &canvas);

    /**
     * @brief Sets whether diagonals should be considered in continguous calculations.
     * @param useDiagonals Whether diagonals should be considered.
     */
    void setUseDiagonals(bool useDiagonals);

    /**
     * @brief Sets whether the fill should act tiled or not.
     * @param tiled Whether the view is tiled.
     */
    void setTiled(bool tiled);

private:

    /**
     * @brief Helper method to get all coordinates next to the given coordinate, including diagonals if useDiagonals is true.
     * @param x The x coordinate of the center pixel.
     * @param y The y coordinate of the center pixel.
     * @returns A vector of neighboring coordinates, in the form {x, y}.
     */
    vector<vector<int>> getPixelNeighbors(int x, int y);

    /**
     * @brief Helper method for fill. Used for inner recursion.
     * @param x The x coordinate of the current pixel.
     * @param y The y coordinate of the current pixel.
     * @param canvas The color to fill.
     * @param searchedPoints Points that have already been processed by the fill algorithm.
     * @param centerColor The color to replace.
     */
    void fillHelper(int x, int y, Canvas& canvas, vector<vector<int>>& searchedPoints, QRgb centerColor);

    /**
     * @brief Helper method to check if a coordinate is non-negative and in the sprite's bounds.
     * @param x The x coordinate.
     * @param y The y coordinate.
     */
    bool checkInBounds(int x, int y);

    int spriteHeight;

    int spriteWidth;

    QRgb fillColor;

    bool useDiagonals;

    int cardinalDirections[4][2];

    int diagonalDirections[4][2];

    bool tiled;

};

#endif // FILL_H
