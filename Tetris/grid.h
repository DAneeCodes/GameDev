#pragma once
#include <vector>
#include <raylib.h>
using namespace std;

class Grid{
public:
    Grid();
    int grid[20][10];
    void Initialize();
    void Draw(int offsetX, int offsetY);
    void drawLockedBlocks(int offsetX, int offsetY, vector<Texture2D> blockTextures);
    void Print();
    bool isCellOutside(int row, int column);
    bool isCellEmpty(int row, int column);
    int clearFullRows();
    int completed;
    
private:
    bool isRowFull(int row);
    void clearRow(int row);
    void moveRowDown(int row, int numRows);
    int numRows, numCols;
    int cellSize;
    vector<Color> colors;
    bool blockOverlap();
};