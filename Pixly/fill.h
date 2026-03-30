/**
 * @brief Class that can be used to fill a section of the canvas.
 * @date 3/26/2026
 * @author Benjamin Lingwall
 * Reviewed by: Matthew Knudson
 */

#ifndef FILL_H
#define FILL_H
#include <QRgb>
#include "canvas.h"
#include <algorithm>
#include <vector>

using std::vector, std::find;

class Fill
{
private:
    int Height;
    int Width;
    QRgb Color;
    bool UseDiagonals;
    int CardinalDirections[4][2];
    int DiagonalDirections[4][2];

public:
    Fill(int height, int width, QRgb color);
    void setFillColor(QRgb color);
    void fill(int x, int y, Canvas &snapshot);
    void setUseDiagonals(bool);

private:
    vector<vector<int>> getPixelNeighbors(int x, int y, vector<vector<int>> neighbors);

    void fillHelper(int x, int y, Canvas &snapshot, vector<vector<int>> &searchedPoints, QRgb centerColor);

    bool checkInBounds(int x, int y);
};

#endif // FILL_H
