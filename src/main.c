#include <string.h>
#include "raylib.h"
#include "boletim.h"

Color obterCorStatus(const char *status) {
    if (strcmp(status, "Aprovado") == 0) {
        return (Color){22, 163, 74, 255}; // verde
    } else if (strcmp(status, "Recuperacao") == 0) {
        return (Color){217, 119, 6, 255}; // amber / laranja
    } else {
        return (Color){220, 38, 38, 255}; // vermelho
    }
}

float calcularCRGeral(const Disciplina lista[], int total) {
    if (total == 0) return 0.0f;
    float soma = 0.0f;
    for (int i = 0; i < total; i++) {
        soma += lista[i].media;
    }
    return soma / total;
}

int main(void) {
    Disciplina boletim[MAX_DISCIPLINAS];
    int total = 0;

    carregarBoletim(boletim, &total);

    if (total == 0) {
        Disciplina d1 = {"D1164T01", "Algoritmos e Programação", 8.5f, 7.0f, 0.0f, 90, ""};
        Disciplina d2 = {"D1343T01", "Programacao Basica Aplicada", 9.0f, 8.5f, 0.0f, 95, ""};
        Disciplina d3 = {"D1192T01", "Engenharia de Requisitos", 5.0f, 5.5f, 0.0f, 85, ""};
    
        calcularSituacao(&d1);
        calcularSituacao(&d2);
        calcularSituacao(&d3);

        boletim[0] = d1;
        boletim[1] = d2;
        boletim[2] = d3;
        total = 3;

        salvarBoletim(boletim, total);
    }

    const int LARGURA = 960;
    const int ALTURA = 640;

    InitWindow(LARGURA, ALTURA, "Gerenciador Academico - ADS");
    SetTargetFPS(60);

    Font fonte = LoadFontEx("assets/fonts/Inter.ttf", 32, 0, 250);
    SetTextureFilter(fonte.texture, TEXTURE_FILTER_BILINEAR);

    Color corFundo = (Color){241, 245, 249, 255}; // cinza claro
    Color corHeader = (Color){15, 23, 42, 255}; // azul marinho
    Color corCard = WHITE;
    Color corBorda = (Color){203, 213, 225, 255};
    Color corTextoPrim = (Color){30, 41, 59, 255};
    Color corTextoSec = (Color){100, 116, 139, 255};

    while (!WindowShouldClose()) {
        float crGeral = calcularCRGeral(boletim, total);

        BeginDrawing();
            ClearBackground(corFundo);

            DrawRectangle(0, 0, LARGURA, 85, corHeader);
            DrawTextEx(fonte, "Gerenciador Academico - ADS", (Vector2){35, 20}, 26, 1.0f, WHITE);
            DrawTextEx(fonte, TextFormat("CR Geral: %.2f", crGeral), (Vector2){LARGURA - 210, 32}, 22, 1.0f, (Color){56, 189, 248, 255});

            for (int i = 0; i < total; i++) {
                float cardY = 110.0f + (i * 88.0f);
                Rectangle cardRect = {35, cardY, LARGURA - 70, 74};

                // Fundo e borda arredondada do card
                DrawRectangleRounded(cardRect, 0.12f, 8, corCard);
                DrawRectangleRoundedLinesEx(cardRect, 0.12f, 8, 1.5f, corBorda);

                // Coluna Esquerda: Código e Nome da Disciplina
                DrawTextEx(fonte, boletim[i].codigo, (Vector2){55, cardY + 12}, 15, 1.0f, corTextoSec);
                DrawTextEx(fonte, boletim[i].nome, (Vector2){55, cardY + 33}, 21, 1.0f, corTextoPrim);

                // Coluna Central: Notas e Frequência
                DrawTextEx(fonte,
                    TextFormat("N1: %.1f   |   N2: %.1f   |   Freq: %d%%",
                    boletim[i].nota1, boletim[i].nota2, boletim[i].frequencia),
                    (Vector2){460, cardY + 27}, 18, 1.0f, corTextoSec);

                // Coluna Direita: Média em destaque + Badge de Situação
                DrawTextEx(fonte,
                    TextFormat("%.2f", boletim[i].media),
                    (Vector2){720, cardY + 23}, 24, 1.0f, corTextoPrim);

                Color corBadge = obterCorStatus(boletim[i].status);
                Rectangle badgeRect = {785, cardY + 21, 125, 32};
                DrawRectangleRounded(badgeRect, 0.3f, 8, corBadge);
                DrawTextEx(fonte, boletim[i].status, (Vector2){797, cardY + 28}, 15, 1.0f, WHITE);
            }

        EndDrawing();
    }

    UnloadFont(fonte);
    CloseWindow();
    return 0;
}