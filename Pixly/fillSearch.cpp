
#include <vector>
#include <algorithm>

using std::vector, std::find;

class CanvasSnapshot{
    public:
    vector<unsigned char> getPixels(vector<int[2]>);
    void setPixels(vector<int[2]>, vector<unsigned char>);
};

class FillTool{

    private:
    int Height;
    int Width;
    unsigned char Color;

    public:
    FillTool(int height, int width, unsigned char color = 0){
        Height = height;
        Width = width;
        Color = color;
    }
    void SetFillColor(unsigned char color){
        Color = color;
    }
    void Fill(int x, int y, CanvasSnapshot& snapshot, vector<int[2]>& searchedPoints = vector<int[2]>(), unsigned char* centerColor = nullptr){
        if (!CheckInBounds(x, y)){
            // throw "Center fill pixel is out of bounds";
            return;
        }
        else {
            searchedPoints.push_back({x, y});
        }
        
        if (centerColor == nullptr){
            centerColor = &snapshot.getPixels(vector<int[2]>{{x, y}}).at(0);
        }
        if (snapshot.getPixels(vector<int[2]>{{x, y}}).at(0) == *centerColor){
            snapshot.setPixels(vector<int[2]>{{x, y}}, vector<unsigned char>{Color});
        }
        for (auto neighborCoords : GetPixelNeighbors(x, y)){
            if (find(searchedPoints.begin(), searchedPoints.end(), neighborCoords) == searchedPoints.end()){
                Fill(neighborCoords[0], neighborCoords[1], snapshot, searchedPoints, centerColor);
            }
        }
    }

    private:
    vector<int[2]> GetPixelNeighbors(int x, int y){

        vector<int[2]> neighbors{};

        // iterate over each direction from pixel
        for (int i = -1; i <= 1; i++){
            for (int j = -1; j <= 1; j++){
                // don't return center pixel
                if (i == 0 && j == 0){
                    continue;
                }
                // if (CheckInBounds(x+i, y+j)){
                    neighbors.push_back({x+i, y+j});
                // }
            }
        }

        return neighbors;
    }

    bool CheckInBounds(int x, int y){
        if (x < 0 || y < 0){
            return false;
        }
        else if (x >= Width || y >= Height){
            return false;
        }
        return true;
    }
};