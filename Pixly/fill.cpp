
#include <vector>
#include <algorithm>
#include <QRgb>
#include "canvas.h"
#include "fill.h"

using std::vector, std::find;

    Fill::Fill(int height, int width, QRgb color = 0){
        Height = height;
        Width = width;
        Color = color;
        UseDiagonals = false;
    }
    void Fill::setFillColor(QRgb color){
        Color = color;
    }
    void Fill::fill(int x, int y, Canvas& snapshot){
        vector<int[2]> searchedPoints{};
        fillHelper(x, y, snapshot, searchedPoints, 0);
    }

    void Fill::fillHelper(int x, int y, Canvas& snapshot, vector<int[2]>& searchedPoints, QRgb centerColor = 0){
        if (!checkInBounds(x, y)){
            return;
        }
        else {
            searchedPoints.push_back({x, y});
        }

        if (centerColor == 0){
            centerColor = snapshot.getPixel(x, y);
        }
        if (snapshot.getPixel(x, y) == centerColor){
            snapshot.setPixel(x, y, Color);
        }
        for (auto neighborCoords : getPixelNeighbors(x, y)){
            if (find(searchedPoints.begin(), searchedPoints.end(), neighborCoords) == searchedPoints.end()){
                fillHelper(neighborCoords[0], neighborCoords[1], snapshot, searchedPoints, centerColor);
            }
        }
    }

    void Fill::setUseDiagonals(bool useDiagonals) {
        this->UseDiagonals = useDiagonals;
    }

    vector<int[2]> Fill::getPixelNeighbors(int x, int y){

        vector<int[2]> neighbors{};

        // iterate over each direction from pixel
        for (auto [i, j] : vector<int[2]>{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}){
            neighbors.push_back({x+i, y+j});
        }

        if (UseDiagonals){
            for (auto [i, j] : vector<int[2]>{{1, 1}, {-1, 1}, {1, -1}, {-1, -1}}){
                neighbors.push_back({x+i, y+j});
            }
        }

        return neighbors;
    }

    bool Fill::checkInBounds(int x, int y){
        if (x < 0 || y < 0){
            return false;
        }
        else if (x >= Width || y >= Height){
            return false;
        }
        return true;
    }
