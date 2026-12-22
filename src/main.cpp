#include "raylib.h"

int main() {
    InitWindow(1280, 720, "Survivors");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(DARKGRAY);
        DrawText("It works!", 40, 40, 40, RAYWHITE);
        EndDrawing();
    }

    CloseWindow();
}