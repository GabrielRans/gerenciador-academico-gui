#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "raylib.h"
#include "boletim.h"

Color obterCorStatus(const char *status) {
    if (strcmp(status, "Aprovado") == 0) {
        return (Color){22, 163, 74, 255};
    } else if (strcmp(status, "Recuperacao") == 0) {
        return (Color){217, 119, 6, 255};
    } else {
        return (Color){220, 38, 38, 255};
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

void atualizarCampoTexto(char *buffer, int maxTam, bool apenasNumerico) {
    int tecla = GetCharPressed();
    while (tecla > 0) {
        int len = (int)strlen(buffer);
        if (len < maxTam - 1) {
            bool valido = false;
            if (apenasNumerico) {
                if ((tecla >= '0' && tecla <= '9') || tecla == '.') {
                    valido = true;
                }
            } else {
                if (tecla >= 32 && tecla <= 125) {
                    valido = true;
                }
            }

            if (valido) {
                buffer[len] = (char)tecla;
                buffer[len + 1] = '\0';
            }
        }
        tecla = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE)) {
        int len = (int)strlen(buffer);
        if (len > 0) {
            buffer[len - 1] = '\0';
        }
    }
}

void desenharInput(Font fonte, const char *rotulo, const char *texto, Rectangle area, bool ativo) {
    DrawTextEx(fonte, rotulo, (Vector2){area.x, area.y - 22}, 15, 1.0f, (Color){51, 65, 85, 255});

    Color corBorda = ativo ? (Color){37, 99, 235, 255} : (Color){203, 213, 225, 255};
    float espessura = ativo ? 2.0f : 1.2f;

    DrawRectangleRounded(area, 0.15f, 6, (Color){248, 250, 252, 255});
    DrawRectangleRoundedLinesEx(area, 0.15f, 6, espessura, corBorda);

    const char *exibicao = ativo ? TextFormat("%s|", texto) : texto;
    DrawTextEx(fonte, exibicao, (Vector2){area.x + 12, area.y + 9}, 18, 1.0f, (Color){15, 23, 42, 255});
}

int main(void) {
    Disciplina boletim[MAX_DISCIPLINAS];
    int total = 0;

    carregarBoletim(boletim, &total);

    if (total == 0) {
        Disciplina d1 = {"D1164T01", "Algoritmos e Programacao", 8.5f, 7.5f, 0.0f, 90, ""};
        Disciplina d2 = {"D1343T01", "Programacao Basica Aplicada", 9.0f, 8.5f, 0.0f, 95, ""};
        calcularSituacao(&d1);
        calcularSituacao(&d2);
        boletim[0] = d1;
        boletim[1] = d2;
        total = 2;
        salvarBoletim(boletim, total);
    }

    const int LARGURA = 980;
    const int ALTURA = 650;

    InitWindow(LARGURA, ALTURA, "Gerenciador Academico - ADS");
    SetTargetFPS(60);

    Font fonte = LoadFontEx("assets/fonts/Inter.ttf", 32, 0, 250);
    SetTextureFilter(fonte.texture, TEXTURE_FILTER_BILINEAR);

    Color corFundo     = (Color){241, 245, 249, 255};
    Color corHeader    = (Color){15, 23, 42, 255};
    Color corCard      = WHITE;
    Color corBorda     = (Color){203, 213, 225, 255};
    Color corTextoPrim = (Color){30, 41, 59, 255};
    Color corTextoSec  = (Color){100, 116, 139, 255};

    bool modalAberto = false;
    int campoAtivo = 0;
    char inCodigo[20] = "";
    char inNome[60]   = "";
    char inN1[10]     = "";
    char inN2[10]     = "";
    char inFreq[10]   = "";
    char msgErro[80]  = "";

    // Botões do Cabeçalho
    Rectangle btnOrdenarRect  = {LARGURA - 615, 22, 165, 42};
    Rectangle btnNovoRect     = {LARGURA - 435, 22, 185, 42};

    // Campos do Modal
    Rectangle boxCodigo       = {270, 185, 440, 38};
    Rectangle boxNome         = {270, 255, 440, 38};
    Rectangle boxN1           = {270, 325, 136, 38};
    Rectangle boxN2           = {422, 325, 136, 38};
    Rectangle boxFreq         = {574, 325, 136, 38};
    Rectangle btnCancelarRect = {270, 415, 210, 44};
    Rectangle btnSalvarRect   = {500, 415, 210, 44};

    while (!WindowShouldClose()) {
        Vector2 mouse = GetMousePosition();
        bool clicou = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

        // --- 1. LÓGICA DE INTERAÇÃO ---
        if (!modalAberto) {
            // Clique em "+ Nova Disciplina"
            if (clicou && CheckCollisionPointRec(mouse, btnNovoRect)) {
                if (total < MAX_DISCIPLINAS) {
                    modalAberto = true;
                    campoAtivo = 0;
                    inCodigo[0] = '\0';
                    inNome[0]   = '\0';
                    inN1[0]     = '\0';
                    inN2[0]     = '\0';
                    inFreq[0]   = '\0';
                    msgErro[0]  = '\0';
                }
            }

            // Clique em "Ordenar Ranking" (Bubble Sort)
            if (clicou && CheckCollisionPointRec(mouse, btnOrdenarRect) && total > 1) {
                ordenarPorMedia(boletim, total);
                salvarBoletim(boletim, total);
            }

            // Clique no botão "X" de excluir em algum card
            for (int i = 0; i < total; i++) {
                float cardY = 110.0f + (i * 88.0f);
                Rectangle btnExcluirRect = {LARGURA - 75, cardY + 21, 30, 32};

                if (clicou && CheckCollisionPointRec(mouse, btnExcluirRect)) {
                    removerDisciplina(boletim, &total, i);
                    salvarBoletim(boletim, total);
                    break; // Sai do laço pois o tamanho do vetor mudou
                }
            }
        } else {
            if (clicou) {
                if (CheckCollisionPointRec(mouse, boxCodigo))    campoAtivo = 0;
                else if (CheckCollisionPointRec(mouse, boxNome)) campoAtivo = 1;
                else if (CheckCollisionPointRec(mouse, boxN1))   campoAtivo = 2;
                else if (CheckCollisionPointRec(mouse, boxN2))   campoAtivo = 3;
                else if (CheckCollisionPointRec(mouse, boxFreq)) campoAtivo = 4;
            }

            if (IsKeyPressed(KEY_TAB)) {
                campoAtivo = (campoAtivo + 1) % 5;
            }

            if (campoAtivo == 0)      atualizarCampoTexto(inCodigo, sizeof(inCodigo), false);
            else if (campoAtivo == 1) atualizarCampoTexto(inNome, sizeof(inNome), false);
            else if (campoAtivo == 2) atualizarCampoTexto(inN1, sizeof(inN1), true);
            else if (campoAtivo == 3) atualizarCampoTexto(inN2, sizeof(inN2), true);
            else if (campoAtivo == 4) atualizarCampoTexto(inFreq, sizeof(inFreq), true);

            if ((clicou && CheckCollisionPointRec(mouse, btnCancelarRect)) || IsKeyPressed(KEY_ESCAPE)) {
                modalAberto = false;
            }

            if (clicou && CheckCollisionPointRec(mouse, btnSalvarRect)) {
                if (strlen(inCodigo) == 0 || strlen(inNome) == 0) {
                    strcpy(msgErro, "Preencha pelo menos o codigo e o nome da disciplina.");
                } else {
                    Disciplina nova;
                    strcpy(nova.codigo, inCodigo);
                    strcpy(nova.nome, inNome);
                    nova.nota1 = (float)atof(inN1);
                    nova.nota2 = (float)atof(inN2);
                    nova.frequencia = atoi(inFreq);

                    if (nova.nota1 < 0) nova.nota1 = 0;
                    if (nova.nota1 > 10) nova.nota1 = 10;
                    if (nova.nota2 < 0) nova.nota2 = 0;
                    if (nova.nota2 > 10) nova.nota2 = 10;
                    if (nova.frequencia < 0) nova.frequencia = 0;
                    if (nova.frequencia > 100) nova.frequencia = 100;

                    calcularSituacao(&nova);
                    boletim[total] = nova;
                    total++;
                    salvarBoletim(boletim, total);

                    modalAberto = false;
                }
            }
        }

        // --- 2. RENDERIZAÇÃO ---
        float crGeral = calcularCRGeral(boletim, total);

        BeginDrawing();
            ClearBackground(corFundo);

            // Header
            DrawRectangle(0, 0, LARGURA, 85, corHeader);
            DrawTextEx(fonte, "Gerenciador Academico - ADS", (Vector2){35, 20}, 26, 1.0f, WHITE);
            DrawTextEx(fonte, TextFormat("Disciplinas matriculadas: %d", total), (Vector2){35, 52}, 16, 1.0f, (Color){148, 163, 184, 255});

            // Botão "Ordenar Ranking"
            Color corBtnOrd = CheckCollisionPointRec(mouse, btnOrdenarRect) && !modalAberto
                              ? (Color){51, 65, 85, 255}
                              : (Color){30, 41, 59, 255};
            DrawRectangleRounded(btnOrdenarRect, 0.2f, 8, corBtnOrd);
            DrawTextEx(fonte, "Ordenar Ranking", (Vector2){btnOrdenarRect.x + 16, btnOrdenarRect.y + 11}, 17, 1.0f, WHITE);

            // Botão "+ Nova Disciplina"
            Color corBtnNovo = CheckCollisionPointRec(mouse, btnNovoRect) && !modalAberto
                               ? (Color){59, 130, 246, 255}
                               : (Color){37, 99, 235, 255};
            DrawRectangleRounded(btnNovoRect, 0.2f, 8, corBtnNovo);
            DrawTextEx(fonte, "+ Nova Disciplina", (Vector2){btnNovoRect.x + 22, btnNovoRect.y + 11}, 18, 1.0f, WHITE);

            // Card CR Geral
            DrawRectangleRounded((Rectangle){LARGURA - 235, 18, 200, 50}, 0.2f, 8, (Color){30, 41, 59, 255});
            DrawTextEx(fonte, TextFormat("CR Geral: %.2f", crGeral), (Vector2){LARGURA - 210, 32}, 22, 1.0f, (Color){56, 189, 248, 255});

            // Estado vazio caso todas as disciplinas sejam excluídas
            if (total == 0) {
                DrawTextEx(fonte, "Nenhuma disciplina cadastrada. Clique em '+ Nova Disciplina' para comecar.",
                           (Vector2){175, 310}, 19, 1.0f, corTextoSec);
            }

            // Lista de Cards
            for (int i = 0; i < total; i++) {
                float cardY = 110.0f + (i * 88.0f);
                Rectangle cardRect = {35, cardY, LARGURA - 70, 74};

                DrawRectangleRounded(cardRect, 0.12f, 8, corCard);
                DrawRectangleRoundedLinesEx(cardRect, 0.12f, 8, 1.5f, corBorda);

                DrawTextEx(fonte, boletim[i].codigo, (Vector2){55, cardY + 12}, 15, 1.0f, corTextoSec);
                DrawTextEx(fonte, boletim[i].nome, (Vector2){55, cardY + 33}, 21, 1.0f, corTextoPrim);

                DrawTextEx(fonte,
                           TextFormat("N1: %.1f   |   N2: %.1f   |   Freq: %d%%",
                                      boletim[i].nota1, boletim[i].nota2, boletim[i].frequencia),
                           (Vector2){445, cardY + 27}, 18, 1.0f, corTextoSec);

                DrawTextEx(fonte, TextFormat("%.2f", boletim[i].media), (Vector2){700, cardY + 23}, 24, 1.0f, corTextoPrim);

                Color corBadge = obterCorStatus(boletim[i].status);
                Rectangle badgeRect = {765, cardY + 21, 125, 32};
                DrawRectangleRounded(badgeRect, 0.3f, 8, corBadge);
                DrawTextEx(fonte, boletim[i].status, (Vector2){777, cardY + 28}, 15, 1.0f, WHITE);

                // Botão "X" de Exclusão no canto direito do card
                Rectangle btnExcluirRect = {LARGURA - 75, cardY + 21, 30, 32};
                bool hoverExcluir = CheckCollisionPointRec(mouse, btnExcluirRect) && !modalAberto;
                DrawRectangleRounded(btnExcluirRect, 0.25f, 6, hoverExcluir ? (Color){254, 202, 202, 255} : (Color){241, 245, 249, 255});
                DrawTextEx(fonte, "X", (Vector2){btnExcluirRect.x + 10, btnExcluirRect.y + 7}, 17, 1.0f, (Color){220, 38, 38, 255});
            }

            // Modal de Cadastro
            if (modalAberto) {
                DrawRectangle(0, 0, LARGURA, ALTURA, (Color){15, 23, 42, 160});
                DrawRectangleRounded((Rectangle){240, 120, 500, 370}, 0.08f, 8, WHITE);

                DrawTextEx(fonte, "Cadastrar Nova Disciplina", (Vector2){270, 136}, 22, 1.0f, corTextoPrim);

                desenharInput(fonte, "Codigo (ex: D1341T01)", inCodigo, boxCodigo, campoAtivo == 0);
                desenharInput(fonte, "Nome da Disciplina", inNome, boxNome, campoAtivo == 1);
                desenharInput(fonte, "Nota 1 (0-10)", inN1, boxN1, campoAtivo == 2);
                desenharInput(fonte, "Nota 2 (0-10)", inN2, boxN2, campoAtivo == 3);
                desenharInput(fonte, "Frequencia (%)", inFreq, boxFreq, campoAtivo == 4);

                if (strlen(msgErro) > 0) {
                    DrawTextEx(fonte, msgErro, (Vector2){270, 375}, 15, 1.0f, (Color){220, 38, 38, 255});
                }

                DrawRectangleRounded(btnCancelarRect, 0.18f, 8, (Color){226, 232, 240, 255});
                DrawTextEx(fonte, "Cancelar", (Vector2){btnCancelarRect.x + 68, btnCancelarRect.y + 12}, 18, 1.0f, corTextoPrim);

                DrawRectangleRounded(btnSalvarRect, 0.18f, 8, (Color){22, 163, 74, 255});
                DrawTextEx(fonte, "Salvar Disciplina", (Vector2){btnSalvarRect.x + 35, btnSalvarRect.y + 12}, 18, 1.0f, WHITE);
            }

        EndDrawing();
    }

    UnloadFont(fonte);
    CloseWindow();
    return 0;
}