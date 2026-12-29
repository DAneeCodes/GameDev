#include <iostream>
#include <raylib.h>
#include <vector>
#include "colors.h"
#include "grid.h"
using namespace std;

const Color darkBlue = {20, 30, 70, 255};
Grid::Grid(){
    numRows = 20;
    numCols = 10; 
    cellSize = 30;
    Initialize();
    colors = GetCellColors();
}
void Grid::Initialize(){
    for(int i = 0; i < numRows; i++){
        for(int j = 0; j < numCols; j++){
            grid[i][j] = 0;
        }
    }
}
void Grid::Draw(int offsetX, int offsetY){
    for(int i = 0; i < numRows; i++){
        for(int j = 0; j < numCols; j++){
            DrawRectangle(j * cellSize + offsetX, i * cellSize + offsetY, cellSize - 1, cellSize - 1, darkBlue);
        }
    }
}

void Grid::drawLockedBlocks(int offsetX, int offsetY, vector<Texture2D> blockTextures){
    for(int i = 0; i < numRows; i++){
        for(int j = 0; j < numCols; j++){
            int blockID = grid[i][j];
            if(blockID != 0){
                DrawTexture(blockTextures[blockID - 1], j * cellSize + offsetX, i * cellSize + offsetY, WHITE);
            }
        }
    }
}
void Grid::Print(){
    for(int i = 0; i < numRows; i++){
        for(int j = 0; j < numCols; j++){
            cout << grid[i][j] << " ";
        }
        cout << endl;
    }
}

bool Grid::isCellOutside(int row, int column){
    if(row >= 0 && column >= 0 && row < numRows && column < numCols){
        return false;
    }
    return true;
}

bool Grid::isCellEmpty(int row, int column){
    if(grid[row][column] == 0){
        return true;
    }
    return false;
}

int Grid::clearFullRows()
{
    int completed = 0;
    for(int i = numRows - 1; i >= 0; i--){
        if(isRowFull(i)){
            clearRow(i);
            completed++;
        }
        else if(completed > 0){
            moveRowDown(i, completed);
        }
    }
    return completed;
}

bool Grid::isRowFull(int row){
    for(int column = 0; column < numCols; column++){
        if(isCellEmpty(row, column)){
            return false;
        }
    }
    return true;
}

void Grid::clearRow(int row){
    for(int column = 0; column < numCols; column++){
        grid[row][column] = 0;
    }
}

void Grid::moveRowDown(int row, int numRows){
    for(int column = 0; column < numCols; column++){
        grid[row + numRows][column] = grid[row][column];
        grid[row][column] = 0;
    }
}
