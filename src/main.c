#include "raylib.h"

int main(void) {
    InitWindow(900, 600, "Gerenciador Academico - ADS");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Ambiente Raylib configurado com sucesso!", 220, 280, 20, DARKGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}