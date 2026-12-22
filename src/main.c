#include "raylib.h"
#include "boletim.h"

int main(void) {

    Disciplina d1 = {"D1164T01", "Algoritmos e Programação", 8.5f, 7.5f, 0.0f, 90, ""};

    calcularSituacao(&d1);

    InitWindow(900, 600, "Gerenciador Academico - ADS");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(RAYWHITE);
            
            DrawText("Teste de Dominio (Bloco 2):", 50, 5, 24, DARKBLUE);
            
            DrawText(TextFormat("Disciplina: %s - %s", d1.codigo, d1.nome), 50, 100, 20, DARKGRAY);
            DrawText(TextFormat("Nota: N1 =  %.1f | N2 = %.1f | Freq = %d%%", d1.nota1, d1.nota2, d1.frequencia), 50, 135, 20, DARKGRAY);
            DrawText(TextFormat("Media final: %.2f | Situacao: %s", d1.media, d1.status), 50, 170, 22, DARKGREEN);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}