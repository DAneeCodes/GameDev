#include <raylib.h>
#include <iostream>
#include <fstream>
using namespace std;

Color bg_right = {0, 150, 150, 1};
Color bg_left = {0, 100, 100, 1};

class Ball
{
    public:
    float x, y;
    int speed_x, speed_y;
    int radius;
    
    void Draw()
    {
        DrawCircle(x, y, radius, ORANGE);
    }   
    
    bool Update()
    {
        x += speed_x;
        y += speed_y;
        
        if (x + radius >= GetScreenWidth() || x - radius <= 0)
        {
            Reset();
            return true;
        }
        if (y + radius >= GetScreenHeight() || y - radius <= 0)
        {
            speed_y *= -1;
        }
        return false;
    }
    
    void Reset(){
        x = GetScreenWidth()/2;
        y = GetScreenHeight()/2;
        
        int direction[2] = {-1, 1};
        speed_x *= direction[GetRandomValue(0, 1)];
        speed_y *= direction[GetRandomValue(0, 1)];
    }
};

class Paddle
{
    protected:
    void LimitMovement()
    {
        if (y + height >= GetScreenHeight())
        {
            y = GetScreenHeight() - height - 5;
        }
        if (y <= 0)
        {
            y = 5;
        }
    }
    
    public:
    float x, y;
    float width, height;
    int speed;
    int highScore = 0;
    int paddle_score = 0;
    
    void Draw()
    {
        DrawRectangleRounded(Rectangle{x, y, width, height}, 0.8, 0, WHITE);
    }
    
    void Update()
    {
        if (IsKeyDown(KEY_UP))
        {
            y -= speed;
        }
        if (IsKeyDown(KEY_DOWN))
        {
            y += speed;
        }
        
        ifstream file("HighScore.txt");
        file >> highScore;
        if (paddle_score > highScore)
        {
            highScore = paddle_score;
        }
        ofstream filey("HighScore.txt");
        filey << highScore;
        file.close();
        
        LimitMovement();
    }
};

class cpuPaddle : public Paddle
{
    public:
    int cpu_score = 0;
    float x, y;
    float height, width;
    int speed;
    
    void Draw(){
        DrawRectangleRounded(Rectangle{x, y, width, height}, 0.8, 0, WHITE);
    }
    void Update(int ball_y)
    {
        if (y + height / 2 > ball_y)
        {
            y = y - speed;
        }
        if (y + height / 2 < ball_y)
        {
            y = y + speed;
        }
        LimitMovement();
    }
};

int main()
{
    cout << "Game Started" << endl;
    const int width = 1280;
    const int height = 800;
    Color circle_color = {100, 100, 100, 1};
    InitWindow(width, height, "Ping Pong");
    SetTargetFPS(60);
    
    Ball ball;
    ball.radius = 20;
    ball.x = 400;
    ball.y = 400;
    ball.speed_x = 5;
    ball.speed_y = 5;
    
    Paddle paddle;
    paddle.width = 20;
    paddle.height = 100;
    paddle.x = width - paddle.width - 10;
    paddle.y = height / 2 - paddle.height / 2;
    paddle.speed = 5;

    cpuPaddle cpu;
    cpu.width = 20;
    cpu.height = 100;
    cpu.x = 10;
    cpu.y = height / 2 - cpu.height / 2;
    cpu.speed = 5;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(bg_right);
        DrawRectangle(width/2, 0, width/2, height, bg_left);
        DrawRectangle(width - width/2, 0, width, height, bg_right);
        DrawCircle(width/2, height/2, height/3, RAYWHITE);
        if(ball.Update()){
            paddle.paddle_score = 0;
            cpu.cpu_score = 0;
        }
        ball.Draw();
        paddle.Draw();
        paddle.Update();
        cpu.Draw();
        cpu.Update(ball.y);

        if (CheckCollisionCircleRec(Vector2{ball.x, ball.y}, ball.radius, Rectangle{paddle.x, paddle.y, paddle.width, paddle.height}))
        {
            ball.speed_x *= -1;
            // Push ball out
            ball.x = paddle.x - ball.radius;
            paddle.paddle_score++;
        }
        if (CheckCollisionCircleRec(Vector2{ball.x, ball.y}, ball.radius, Rectangle{cpu.x, cpu.y, cpu.width, cpu.height}))
        {
            ball.speed_x *= -1;
            ball.x = cpu.x + cpu.width + ball.radius;
            cpu.cpu_score++;
        }

        DrawLine(width / 2, 0, width / 2, height, WHITE);
        DrawText(TextFormat("%i", paddle.highScore), width - width / 8, height - height / 20, 40, WHITE);
        DrawText("HighScore: ", width - width / 3.2, height - height / 20, 40, WHITE);
        DrawText(TextFormat("%i", paddle.paddle_score), width - width * 0.25, height / 20, 70, WHITE);
        DrawText(TextFormat("%i", cpu.cpu_score), width - width * 0.75, height / 20, 70, WHITE);

        EndDrawing();
    }
    CloseWindow();
    return 0;
}