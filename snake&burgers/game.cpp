#include <iostream>
#include <fstream>
#include <raylib.h>
#include <raymath.h>
#include <deque>
using namespace std;

Color green = {160, 200, 120, 255};
Color snake = {1, 50, 1, 255};
float cellSize = 30;
float cellCount = 25;
int offset = 75;

double lastUpdatetime = 0;

bool eventTriggered(double interval){
    double currentTime = GetTime();
    if(currentTime - lastUpdatetime >= interval){
        lastUpdatetime = currentTime;
        return true;
    }
    return false;
}

bool ElementInDeque(Vector2 element, deque<Vector2> deque){
    for(unsigned int i = 0; i < deque.size(); i++){
        if(Vector2Equals(deque[i], element)){
            return true;
        }
    }
    return false;
}

class Snake{
    public:
    deque<Vector2> body = {Vector2{5, 9}, Vector2{4, 9}, Vector2{3, 9}};
    Vector2 direction = {1, 0};
    bool addSegment = false;
    
    void Draw(){
        for(unsigned int i = 0; i < body.size(); i++){
            float x = body[i].x;
            float y = body[i].y;
            Rectangle segment = {offset+x*cellSize, offset+y*cellSize, cellSize, cellSize};
            DrawRectangleRounded(segment, 0.7, 5, snake);
        }
    }
    
    void Update(){
        body.push_front(Vector2Add(body[0],direction));
        if(addSegment == true){
            addSegment = false;
        }else{
            body.pop_back();
        }
    }
    
    void Reset(){
        body = {Vector2{6,9},Vector2{5,9},Vector2{4,9}};
        direction = {1,0};
    }
};

class Food{
    public:
    Vector2 position;
    Texture2D texture;
    Food(deque<Vector2> snakeBody) {
        Image image = LoadImage("food.png");
        ImageResizeNN(&image, cellSize, cellSize);
        texture = LoadTextureFromImage(image);
        UnloadImage(image);
        position = GenerateRandomPos(snakeBody);
    }
    
    Vector2 GenerateRandomCell(){
        float x = GetRandomValue(0, cellCount - 1);
        float y = GetRandomValue(0, cellCount - 1);
        return Vector2{x,y};
    }
    
    Vector2 GenerateRandomPos(deque<Vector2> snakeBody){
        Vector2 position = GenerateRandomCell();
        while(ElementInDeque(position, snakeBody)){
            position = GenerateRandomCell();
        }
        return position;
    }
    void Draw(){
        DrawTexture(texture, offset+position.x*cellSize, offset+position.y*cellSize, WHITE);
    }
    ~Food(){
        UnloadTexture(texture);
    }
};

class Game{
    public:
    Snake snake = Snake();
    Food food = Food(snake.body);
    bool running = true;
    int score = 0;
    int highScore = 0;

    Sound eatSound;
    Sound wallSound;
    
    Game(){
        InitAudioDevice();
        eatSound = LoadSound("Sounds/eatSound.mp3");
        wallSound = LoadSound("Sounds/wallSound.mp3");      
    }

    ~Game(){
        UnloadSound(eatSound);
        UnloadSound(wallSound);
        CloseAudioDevice();
    }

    void Draw(){
        food.Draw();
        snake.Draw();
    }
    
    void Update(){
        if(running){
            snake.Update();
            CheckCollisionWithFood();
            CheckCollisionWithEdges();
            CheckCollisionWithTail();

            ifstream file("HighScore.txt");
            file >> highScore;
            if(highScore < score){
                highScore = score;
            }
            ofstream open("HighScore.txt");
            open << highScore;
            file.close();
        }
    }

    void CheckCollisionWithFood(){
        if(Vector2Equals(snake.body[0], food.position)){
            food.position = food.GenerateRandomPos(snake.body);
            snake.addSegment = true;
            score++;
            PlaySound(eatSound);
        }
    }

    void CheckCollisionWithEdges(){
        if(snake.body[0].x == cellCount || snake.body[0].x == -1){
            GameOver();
            PlaySound(wallSound);
        }
        else if(snake.body[0].y == cellCount || snake.body[0].y == -1){
            GameOver();
            PlaySound(wallSound);
        }
    }

    void CheckCollisionWithTail(){
        deque<Vector2> headlessSnake = snake.body;
        headlessSnake.pop_front();
        if (ElementInDeque(snake.body[0], headlessSnake)){
            GameOver();
            PlaySound(wallSound);
        }
    }

    void GameOver(){
        snake.Reset();
        food.position = food.GenerateRandomPos(snake.body);
        running = false;
        score = 0;
    }
};

int main() {
    
    InitWindow(2*offset+cellSize*cellCount, 2*offset+cellSize*cellCount, "Snake Game");
    SetTargetFPS(60);

    Game game = Game();

    while (!WindowShouldClose()) {
        
        BeginDrawing();

        if(eventTriggered(0.2)){
            game.Update();
        }
        if(IsKeyPressed(KEY_UP) && game.snake.direction.y != 1){
            game.snake.direction = {0, -1};
            game.running = true;
        }
        if(IsKeyPressed(KEY_DOWN) && game.snake.direction.y != -1){
            game.snake.direction = {0, 1};
            game.running = true;
        }
        if(IsKeyPressed(KEY_RIGHT) && game.snake.direction.x != -1){
            game.snake.direction = {1, 0};
            game.running = true;
        }   
        if(IsKeyPressed(KEY_LEFT) && game.snake.direction.x != 1){
            game.snake.direction = {-1, 0};
            game.running = true;
        }

        ClearBackground(green);
        DrawRectangleLinesEx(Rectangle{(float)offset-5, (float)offset-5,(float)cellSize*cellCount+10,(float)cellSize*cellCount+10},5,snake);
        DrawText("Snake & Burger", offset, 20, 30, snake);

        DrawText(TextFormat("%i", game.score), offset-5, cellCount*(cellCount+8.5), 35, snake);
        DrawText("High Score", cellCount*(cellCount+0.5), 20, 30, snake);

        DrawText(TextFormat("%i", game.highScore), cellCount*(cellCount+7.5), 20, 30, snake);
        game.Draw();

        EndDrawing();
    }

    CloseWindow();

    return 0;
}