#include "block.h"

using namespace std;

Block::Block(){
    cellSize = 30;
    rotationState = 0;
    colors = GetCellColors();
    offset_x = 0;
    offset_y = 0;
}

void Block::Draw(int offsetX, int offsetY, Texture2D texture){
    vector<Position> tiles = getCellPositions();
    for(Position item: tiles){
        DrawTexture(texture, item.column * cellSize + offsetX, item.row * cellSize + offsetY, WHITE);
    }
}

void Block::Move(int rows, int columns){
    offset_x += rows;
    offset_y += columns;
}

vector<Position> Block::getCellPositions(){
    vector<Position> tiles = cells[rotationState];
    vector<Position> movedTiles;
    for(Position item: tiles){
        Position newPos = Position(item.row + offset_x, item.column + offset_y);
        movedTiles.push_back(newPos);
    }
    return movedTiles;
}

void Block::rotateBlock(){
    rotationState++;
    if(rotationState == (int)cells.size()){
        rotationState = 0;
    }
}

void Block::undoRotation(){
    rotationState--;
    if(rotationState <= -1){
        rotationState = (int)cells.size() - 1;
    }
}