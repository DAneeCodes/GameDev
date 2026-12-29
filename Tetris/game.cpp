#include "game.h"
#include <random>
#include "grid.h"
#include <fstream>

Game::Game(){
    blocks = getAllBlocks();
    currentBlock = randomBlock();
    nextBlock = randomBlock();
    gameOver = false;
    score = 0;

    blockTextures = {
        LoadTexture("Textures/blueBlock.png"),
        LoadTexture("Textures/greenBlock.png"),
        LoadTexture("Textures/redBlock.png"),
        LoadTexture("Textures/orangeBlock.png"),
        LoadTexture("Textures/yellowBlock.png"),
        LoadTexture("Textures/purpleBlock.png"),
        LoadTexture("Textures/cyanBlock.png"),
    };
}


Block Game::randomBlock()
{
    if (blocks.empty())
    {
        blocks = getAllBlocks();
    }
    int rNum = rand() % blocks.size();
    Block block = blocks[rNum];
    blocks.erase(blocks.begin() + rNum);
    return block;
}

vector<Block> Game::getAllBlocks()
{
    return {IBlock(), JBlock(), LBlock(), TBlock(), SBlock(), ZBlock(), OBlock()};
}

void Game::Draw()
{
    grid.Draw(10, 10);
    grid.drawLockedBlocks(10, 10, blockTextures);
    if(!gameOver){
        currentBlock.Draw(10, 10, blockTextures[currentBlock.id - 1]);
        switch(nextBlock.id){
            case 3:
            nextBlock.Draw(260, 290, blockTextures[nextBlock.id - 1]);
            break;
            case 6:
            nextBlock.Draw(255, 275, blockTextures[nextBlock.id - 1]);
            break;
            default:
            nextBlock.Draw(270, 270, blockTextures[nextBlock.id - 1]);
            break;    
        }
    }
}

void Game::handleInput()
{
    int keyPressed = GetKeyPressed();
    if(gameOver && keyPressed != 0){
        gameOver = false;
        Reset();
    }
    switch (keyPressed)
    {
        case KEY_LEFT:
        moveBlockLeft();
        break;
        
        case KEY_RIGHT:
        moveBlockRight();
        break;
        
        case KEY_DOWN:
        moveBlockDown();
        UpdateScore(0, 1);
        break;
        
        case KEY_UP:
        rotateBlocks();
        break;
    }
}

void Game::moveBlockLeft()
{
    if(!gameOver){
        currentBlock.Move(0, -1);
        if(isBlockOutside() || blockFits() == false){
            currentBlock.Move(0, 1);
        }
    }
}

void Game::moveBlockRight()
{
    if(!gameOver){
        currentBlock.Move(0, 1);
        if(isBlockOutside() || blockFits() == false){
            currentBlock.Move(0, -1);
        }
    }
}

void Game::moveBlockDown()
{
    if(!gameOver){
        currentBlock.Move(1, 0);
        if(isBlockOutside() || blockFits() == false){
            currentBlock.Move(-1, 0);
            LockBlock();
        }
    }
}

bool Game::isBlockOutside(){
    vector<Position> tiles = currentBlock.getCellPositions();
    for(Position item: tiles){
        if(grid.isCellOutside(item.row, item.column)){
            return true;
        }
    }
    return false;
}

void Game::rotateBlocks(){
    if(!gameOver){
        currentBlock.rotateBlock();
        if(isBlockOutside()){
            currentBlock.undoRotation();
        }
    }
}

void Game::LockBlock(){
    vector<Position> tiles = currentBlock.getCellPositions();
    for(Position item: tiles){
        grid.grid[item.row][item.column] = currentBlock.id;
    }
    currentBlock = nextBlock;
    if(blockFits() == false){
        gameOver = true;
        return;
    }
    nextBlock = randomBlock();
    int score = grid.clearFullRows();
    UpdateScore(score, 0);
}

void Game::UpdateScore(int linesCleared, int moveDownPoints){
    switch(linesCleared){
        case 1:
        score += 100;
        case 2:
        score += 200;
        case 3:
        score += 500;
        default:
        break;
    }
    score += moveDownPoints;
}

bool Game::blockFits(){
    vector<Position> tiles = currentBlock.getCellPositions();
    for(Position item: tiles){
        if(grid.isCellEmpty(item.row, item.column) == false){
            return false;
        }
    }
    return true;
}

void Game::Reset(){
    grid.Initialize();
    blocks = getAllBlocks();
    currentBlock = randomBlock();
    nextBlock = randomBlock();
    score = 0;
}

Game::~Game(){
    for(Texture2D texture: blockTextures){
        UnloadTexture(texture);
    }
}