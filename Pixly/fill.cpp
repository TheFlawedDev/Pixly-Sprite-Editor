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

Fill::Fill(int height, int width, QRgb color = 0) : CardinalDirections{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}, DiagonalDirections{{1, 1}, {-1, -1}, {-1, 1}, {1, -1}}
{
    Height = height;
    Width = width;
    Color = color;
    UseDiagonals = false;
}

void Fill::setFillColor(QRgb color)
{
    Color = color;
}

void Fill::fill(int x, int y, Canvas& snapshot)
{
    vector<vector<int>> searchedPoints{};
    fillHelper(x, y, snapshot, searchedPoints, snapshot.getPixel(x, y));
}

void Fill::fillHelper(int x, int y, Canvas& snapshot, vector<vector<int>>& searchedPoints, QRgb centerColor)
{
    if (!checkInBounds(x, y))
    {
        return;
    }
    else
    {
        searchedPoints.push_back(vector<int> {x, y});
    }

    if (snapshot.getPixel(x, y) == centerColor)
    {
        snapshot.setPixel(x, y, Color);
        for (vector<int> neighborCoords : getPixelNeighbors(x, y, vector<vector<int>>()))
        {
            if (find(searchedPoints.begin(), searchedPoints.end(), neighborCoords) == searchedPoints.end())
            {
                fillHelper(neighborCoords[0], neighborCoords[1], snapshot, searchedPoints, centerColor);
            }
        }
    }

}

void Fill::setUseDiagonals(bool useDiagonals)
{
    this->UseDiagonals = useDiagonals;
}

vector<vector<int>> Fill::getPixelNeighbors(int x, int y, vector<vector<int>> neighbors)
{
    // iterate over each direction from pixel
    for (auto [i, j] : CardinalDirections)
    {
        neighbors.push_back(vector<int> {x+i, y+j});
    }

    if (UseDiagonals)
    {
        for (auto [i, j] : DiagonalDirections)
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
    else if (x >= Width || y >= Height)
    {
        return false;
    }
    return true;
}
