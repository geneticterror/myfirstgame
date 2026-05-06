/*
Состоит из 2х частей:
в 1 части определяют переменные и игровые объекты, создается игровое окно
2 часть - игровой цикл - отвечает за обработку пользовательского ввода, обновление положений игровых объектов, проверку столкновений и отрисовку
Игровой цикл состоит из 3х частей:
1 обработка событий (проверить, не произошло ли в игре какое-либо событие, например выход из игры)
2 обновление позиций(обновляет положение всех игровых объектов)
3 рисование объектов
цвета в raylib - red, green, blue, alpha - значение компонентов варьируется от 0 до 255, где 0 - отсутствие цвета, 255 - полная интенсивность
альфа компонент - прозрачность цвета
*/
#include <vector>
#include <string>
#include <cmath>
#include <string>
#include <iostream>
#include <cstdlib>
#include <raylib.h>
#include <ctime>
#include <chrono>
using namespace std;
using namespace std::chrono;
#define TARGET_FPS 100

#define SCREEN_WIDTH 800 // ширина экрана
#define SCREEN_HEIGHT 800 // высота экрана
#define UPPER_PANEL 200
#define REC_WIDTH 100 // переменные координат прямоугольника
#define REC_HEIGTH 50 // переменные координат прямоугольника
#define PLAYTIME 90


#define UPPER_BOARD 500
#define LOWER_BOARD 650
#define JUMP_SPEED 2
#define padenie 0.2f
#define BULLET_SPEED 8
#define BULLET_RADIUS 8
string time_to_string(int seconds) // собственная функция превращения секунд в минуты + секунды
{
    int minuts = seconds / 60;
    int sec = seconds % 60;

    string total = to_string(minuts) + ":"; // превращает число в строку, стандартная функция
    if (sec < 10)
    {
        total += "0";
    }
    total += to_string(sec);

    return total;
}

//функция создания препятствия
pair <Rectangle, bool> createObstacle()
{
    Rectangle obstacle = {
        (float)800,
        (float)700,
        REC_WIDTH,
        REC_HEIGTH
    };
    return {obstacle, false};
}

//функция для прыжка, падения, скорости падения, нажатия клавиши
void updatePlayer(Rectangle &player, bool &isJump, bool &isFall, float &skorostpadenia)
{
    if (IsKeyPressed(KEY_SPACE) &&  isFall == false)
        {
            isJump = true;
        }

        if (isJump and player.y > UPPER_BOARD)
        {
            player.y -= JUMP_SPEED;
        }
        else
        {
            isJump = false;
            isFall = true;
        }
        if (isFall and player.y < LOWER_BOARD)
        {
            //player.y += JUMP_SPEED;
            skorostpadenia = skorostpadenia + padenie;
            player.y  += skorostpadenia;
        }
        else
        {
            skorostpadenia = 0;
            isFall = false;
        }
}

 //функция для препятствий

 void updateObstacles(
    vector<pair<Rectangle, bool>> &recs,
    Rectangle player,
    int &score,
    bool &GameOver,
    bool &showloser,
    steady_clock::time_point &loserclear
 )
{
    for (int i = 0; i < recs.size(); i++)
        {
            recs[i].first.x -= 3;
            recs[i].first.y = 600 + (sin(recs[i].first.x*0.01))*100;
            if (!recs[i].second && recs[i].first.x + REC_WIDTH < player.x)
            {
                score++;
                recs[i].second = true;
            }
            if (CheckCollisionRecs(player, recs[i].first))
            {
                GameOver = true;
                showloser = true;
                score = 0;
                loserclear = steady_clock::now();
            }
        }
}

//функция рисования
void drawUI(Rectangle menu, int score, string text,int seconds_left)
{
        DrawRectangleRec(menu, GREEN);
        string output = text + to_string(score);
        DrawText(output.c_str(), 500, 100, 50, BLACK);
        string timer = "Time: " + time_to_string(seconds_left);
        DrawText(timer.c_str(), 20, 100, 70, BLACK);
}

// проверка проигрыша и показ надписи
void drawGameOver(bool GameOver)
{
    if (GameOver)
        {
            DrawText ("LOSER", 300, 400, 80, RED);
        }
}
//функция отвечает за препятствия
void drawObstacles(const vector<pair<Rectangle, bool>> &recs)
{
    for (int i = 0; i < recs.size(); i++)
        {
            DrawRectangleRec(recs[i].first, RED); 
        }
}

//функция для создания пули
Vector2 createBullet(Rectangle player)
{
    Vector2 bullet = {
        player.x + player.width,
        player.y + player.height / 2
    };
    return bullet;
}

//функция обновления пуль
void updateBullets(
    vector<Vector2> &bullets,
    vector<pair<Rectangle,bool>> &recs,
    int &score
)
{
    for (int i = 0; i < bullets.size();)
    {
        bullets[i].x += BULLET_SPEED;
        bool deleteBullet = false;
        if (bullets[i].x > SCREEN_WIDTH)
        {
            deleteBullet = true;
        }
        else
        {
            for (int j = 0; j < recs.size(); j++)
            {
                if (CheckCollisionCircleRec(bullets[i], BULLET_RADIUS, recs[j].first))
                {
                    recs.erase(recs.begin() + j);
                    score++;
                    deleteBullet = true;
                    break;
                }
            }
        }
        if (deleteBullet)
        {
            bullets.erase(bullets.begin()+i);
        }
        else
        {
            i++;
        }
    }
}

void drawBullets(const vector<Vector2> &bullets)
{
    for (int i = 0; i < bullets.size(); i++)
    {
        DrawCircleV(bullets[i], BULLET_RADIUS, BLUE);
    }
}

int main() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "My first game"); // функция создания игрового окна, ширина и высота в пикселях, название игрового окна
    
    auto starttime = steady_clock::now();
    auto playtime_duration = seconds(PLAYTIME);

    SetTargetFPS(TARGET_FPS); // функция задания частоты кадров перед циклом игры, принимает целое число в качестве аргумента
    //по умолчанию скорость игры будет зависеть от скорости компьютера, задавая fps гарантируем, что игра будет работать с одинаковой скоростью на всех пк
    Rectangle menu = {
        (float)0, (float)0, SCREEN_WIDTH, UPPER_PANEL
    };
    srand(time(NULL));
    //Rectangle rec = { (float)800, (float)700, REC_WIDTH, REC_HEIGTH };
    vector<pair<Rectangle, bool>> recs;
    vector <Vector2> bullets;
    

    recs.push_back(createObstacle());
   
    bool GameOver = false;
    bool showloser = false;
    auto loserclear = steady_clock::now();
    //{ (float)(rand() % (SCREEN_WIDTH - REC_WIDTH)), // ограничение чтобы прямоугольник не вылез за правый край экрана
         //(float)(UPPER_PANEL + rand() % (SCREEN_HEIGHT - REC_HEIGTH - UPPER_PANEL)), REC_WIDTH, REC_HEIGTH};
    int score = 0;
    string text = "Score: ";
    bool inRec = false;
    Color color = RED;

    Rectangle player = { (float)50, (float)650, 50, 100 };
    auto start = steady_clock::now();
    bool isJump = false;
    bool isFall = false;
    float skorostpadenia = 0;

    //запуск игрового цикла
    while (!WindowShouldClose()) // проверяет наличие событий, функция закрытия окна
    {
        BeginDrawing(); // функция создает пустой холст, на котором можем рисовать игровые объекты
        ClearBackground(RAYWHITE); // заполнение игрового окна белым цветом, очищение экрана
        auto current = steady_clock::now();
        auto duration = duration_cast<seconds>(current - starttime);
        
        if (duration_cast<seconds>(current - start).count() == 2)
        {
            recs.push_back(createObstacle());
            start = steady_clock::now();
        }
       
        if (duration > playtime_duration)
        {
            break;
        }

        if (IsKeyPressed(KEY_F))
        {
            bullets.push_back(createBullet(player));
        }
        int seconds_left = PLAYTIME - duration.count();

        if(showloser)
        {
            auto ischez = duration_cast<seconds>(current - loserclear).count();
            if (ischez >= 3)
            {
                showloser = false;
                GameOver = false;
            }
        }
        updatePlayer(player, isJump, isFall, skorostpadenia);
        
        updateBullets(bullets, recs, score);

        updateObstacles(recs, player, score, GameOver, showloser, loserclear);
        
        drawUI( menu, score, text, seconds_left);

        drawGameOver(GameOver);
        
        drawObstacles(recs);

        drawBullets(bullets);
        // функция рисования прямоугольника,  начало координат находится в верхнем левом углу
        DrawRectangleRec(player, DARKBLUE);
        EndDrawing(); // функция завершения рисования на холсте
    }
    return 0;
}
