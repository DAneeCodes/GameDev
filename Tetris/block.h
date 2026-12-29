#pragma once
#include <vector>
#include <map>
#include "position.h"
#include "colors.h"

using namespace std;

class Block{
public:
    Block();
    int id;
    map<int, vector<Position>> cells;
    void Draw(int offsetX, int offsetY, Texture2D texture);
    void Move(int offset_x, int offset_y);
    vector<Position> getCellPositions();
    void rotateBlock();
    void undoRotation();

private:
    int cellSize;
    int rotationState;
    vector<Color> colors;
    int offset_x;
    int offset_y;
};