#include <vector>
#include <string>
#include <iostream>
#include <cstdlib>
#include <raylib.h>
#include <ctime>
using namespace std;
#define TARGET_FPS 60

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 800

#define REC_WIDTH 100
#define REC_HEIGTH 50





int main() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "My first game");
    SetTargetFPS(TARGET_FPS);
    vector <pair<int, int>> arr;
    for (int i = 0; i < 100; i++)
    {
        arr.push_back({GetRandomValue(0, 800), GetRandomValue(0, 10)});
    }  
    bool inRec = false;
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        for (int i = 0; i < 100; i++)
        {
            arr[i].second += GetRandomValue(1, 5);
            if (arr[i].second > 800)
            {
                arr[i] = {GetRandomValue(0, 800), 0};
            }
        }
        for (int i = 0; i < 100; i++)
        {
            DrawCircle(arr[i].first, arr[i].second, 10, BLUE);
        }
        EndDrawing();
    }
    return 0;
}