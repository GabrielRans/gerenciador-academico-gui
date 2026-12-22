#include "raylib.h"
#include "boletim.h"

int main(void) {
    Disciplina boletim[MAX_DISCIPLINAS];
    int total = 0;

    carregarBoletim(boletim, &total);

    if (total == 0) {
        Disciplina d1 = {"D1164T01", "Algoritmos e Programação", 8.5f, 7.0f, 0.0f, 90, ""};
        Disciplina d2 = {"D1343T01", "Programacao Basica Aplicada", 9.0f, 8.5f, 0.0f, 95, ""};
    
        calcularSituacao(&d1);
        calcularSituacao(&d2);

        boletim[0] = d1;
        boletim[1] = d2;
        total = 2;

        salvarBoletim(boletim, total);
    }


    InitWindow(900, 600, "Gerenciador Academico - ADS");
    SetTargetFPS(60);

    Font fonteInter = LoadFontEx("assets/fonts/Inter.ttf", 32, 0, 250);
    SetTextureFilter(fonteInter.texture, TEXTURE_FILTER_BILINEAR);

    while (!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(RAYWHITE);
            
            DrawTextEx(fonteInter,
                TextFormat("Boletim Carregado (%d disciplinas em %s):", total, ARQUIVO_DADOS),
                (Vector2){50, 40}, 26, 1.0f, DARKBLUE);
            
            for (int i = 0; i < total; i++) {
                int posY = 90 + (i *65);
                DrawTextEx(fonteInter,
                    TextFormat("%s - %s", boletim[i].codigo, boletim[i].nome),
                    (Vector2){50, posY}, 21, 1.0f, BLACK);
                
                DrawTextEx(fonteInter,
                    TextFormat("N1: %.1f | N2: %.1f | Media: %.2f | Freq: %d%% | %s",
                        boletim[i].nota1, boletim[i].nota2, boletim[i].media,
                        boletim[i].frequencia, boletim[i].status),
                        (Vector2){50, posY + 25}, 18, 1.0f, DARKGREEN);
            }
        EndDrawing();
    }

    UnloadFont(fonteInter);
    CloseWindow();
    return 0;
}