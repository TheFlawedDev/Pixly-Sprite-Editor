/**
 * @brief fill implementation
 * @date 3/26/2026
 * @author Benjamin Lingwall
 * Reviewed by: Matthew Knudson
 */

#include <vector>
#include <algorithm>
#include <QRgb>
#include "canvas.h"
#include "fill.h"

using std::vector, std::find;

Fill::Fill(int height, int width, QRgb color = 0) : cardinalDirections{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}, diagonalDirections{{1, 1}, {-1, -1}, {-1, 1}, {1, -1}}
{
    this->spriteHeight = height;
    this->spriteWidth = width;
    this->fillColor = color;
    this->useDiagonals = false;
    tiled = false;
}

void Fill::setFillColor(QRgb color)
{
    this->fillColor = color;
}

void Fill::fill(int x, int y, Canvas& canvas)
{
    vector<vector<int>> searchedPoints{};
    fillHelper(x, y, canvas, searchedPoints, canvas.getPixel(x, y));
}

void Fill::fillHelper(int x, int y, Canvas& canvas, vector<vector<int>>& searchedPoints, QRgb centerColor)
{
    if (!checkInBounds(x, y))
    {
        return;
    }
    else
    {
        searchedPoints.push_back(vector<int> {x, y});
    }

    if (canvas.getPixel(x, y) == centerColor)
    {
        canvas.setPixel(x, y, this->fillColor);
        for (vector<int> neighborCoords : getPixelNeighbors(x, y))
        {
            if (find(searchedPoints.begin(), searchedPoints.end(), neighborCoords) == searchedPoints.end()) // If a point is not in searchedPoints.
            {
                fillHelper(neighborCoords[0], neighborCoords[1], canvas, searchedPoints, centerColor);
            }
        }
    }

}

void Fill::setUseDiagonals(bool useDiagonals)
{
    this->useDiagonals = useDiagonals;
}

void Fill::setTiled(bool tiled)
{
    this->tiled = tiled;
}

vector<vector<int>> Fill::getPixelNeighbors(int x, int y)
{
    vector<vector<int>> neighbors{};

    // iterate over each direction from pixel
    for (auto [i, j] : cardinalDirections)
    {
        neighbors.push_back(vector<int> {x+i, y+j});
    }

    if (useDiagonals)
    {
        for (auto [i, j] : diagonalDirections)
        {
            neighbors.push_back(vector<int> {x+i, y+j});
        }
    }

    return neighbors;
}

bool Fill::checkInBounds(int x, int y)
{
    if (x < 0 || y < 0)
    {
        return false;
    }
    else if (x >= spriteWidth || y >= spriteHeight)
    {
        return false;
    }
    return true;
}
