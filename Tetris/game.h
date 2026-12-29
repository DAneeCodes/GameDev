#pragma once
#include "grid.h"
#include "blocks.h"

class Game{
public:
    Game();
    ~Game();
    void Draw();
    void handleInput();
    bool gameOver;
    void Reset();
    int score;
    void moveBlockDown();
    
    private:
    Grid grid;
    Block randomBlock();
    vector<Block> getAllBlocks();
    vector<Texture2D> blockTextures;
    void moveBlockLeft();
    void moveBlockRight();
    bool isBlockOutside();
    bool blockFits();
    void rotateBlocks();
    void LockBlock();
    void UpdateScore(int linesCleared, int moveDownPoints);
    vector<Block> blocks;
    Block currentBlock;
    Block nextBlock;
};