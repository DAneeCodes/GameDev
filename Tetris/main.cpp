#include <raylib.h>
#include <iostream>
#include "game.h"

double lastUpdateTime = 0;

bool eventTriggered(double interval){
    double currentTime = GetTime();
    if(currentTime - lastUpdateTime >= interval){
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}

int main()
{
    InitWindow(500, 620, "Tetris");
    SetTargetFPS(60);
    
    Font font = LoadFontEx("Fonts/monogram.ttf", 64, 0, 0);
    
    Game game = Game();
    
    while (!WindowShouldClose())
    {
        const Color darkBlue  = {24, 42, 82, 255};  // #182A52
        const Color lightBlue = {43, 63, 160, 255}; // #2B3F69

        if(eventTriggered(0.25)){
            game.moveBlockDown();
        }
        game.handleInput();
        BeginDrawing();
        ClearBackground(lightBlue);
        DrawTextEx(font, "Score", {355, 20}, 45, 1, cyan);
        DrawTextEx(font, "Next", {365, 170}, 40, 1, cyan);
        if(game.gameOver == true){
            DrawTextEx(font, "Game Over!", {330, 450}, 35, 1, red);
        }
        DrawRectangleRounded({325, 80, 160, 60}, 0.2, 10, darkBlue);
        
        char ScoreText[10];
        sprintf(ScoreText, "%d", game.score);
        Vector2 TextSize = MeasureTextEx(font, ScoreText, 30, 1);

        DrawTextEx(font, ScoreText, {325 + ((160 - TextSize.x)/2), 93}, 30, 1, red);
        DrawRectangleRounded({325, 230, 160, 150}, 0.2, 10, darkBlue);
        game.Draw();
        EndDrawing();
    }
}