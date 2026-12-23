#include "raylib.h"

int main() {
    const int screenWidth = 1280;
    const int screenHeight = 720;

    InitWindow(screenWidth, screenHeight, "Winter Slayer");

    // Store the position for the both of the squares
    Vector2 deltaRectangle = { 0, (float)screenHeight/3.0f };
    Vector2 frameSquare = { 0, (float)screenHeight*(2.0f/3.0f) };

    Vector2 radius = { 40.0f, 40.0f };
    const float speed = 30.0f;

    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        if (IsKeyDown(KEY_W))
         {
          deltaRectangle.y -= GetFrameTime()*6.0f*speed; //go up
         }
        if (IsKeyDown(KEY_S))
         {
          deltaRectangle.y += GetFrameTime()*6.0f*speed; //go up
         }
         if (IsKeyDown(KEY_A))
         {
          deltaRectangle.x -= GetFrameTime()*6.0f*speed; //go up
         }
         if (IsKeyDown(KEY_D))
         {
          deltaRectangle.x += GetFrameTime()*6.0f*speed; //go up
         }

        BeginDrawing();
        ClearBackground(DARKGRAY);

        DrawRectangleV(deltaRectangle,radius, RED);

 

        EndDrawing();
    }

    CloseWindow();
}