#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "raylib.h"
#include "boletim.h"

// --- Funções Auxiliares de Dominio/UI ---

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

// --- Captura digitação do teclado para um buffer de string

void atualizarCampoTexto(char *buffer, int maxTam, bool apenasNumerico) {
    int tecla = GetCharPressed();
    while (tecla > 0) {
        int len = (int)strlen(buffer);
        if (len < maxTam - 1) {
            bool valido = false;
            if (apenasNumerico) {
                // Aceita digitos (0-9) ou ponto decima (.)
                if ((tecla >= '0' && tecla <= '9') || tecla == '.') {
                    valido = true;
                }
            } else {
                // Aceita caracteres imprimiveis (ASCII)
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

    // Apaga o último caractere ao pressionar BACKSPACE
    if (IsKeyPressed(KEY_BACKSPACE)) {
        int len = (int)strlen(buffer);
        if (len > 0) {
            buffer[len - 1] = '\0';
        }
    }
}

// Desenha uma caixa de entrada estilizada com rotulo e foco
void desenharInput(Font fonte, const char *rotulo, const char *texto, Rectangle area, bool ativo) {
    DrawTextEx(fonte, rotulo, (Vector2){area.x, area.y - 22}, 15, 1.0f, (Color){51, 65, 85, 255});

    Color corBorda = ativo ? (Color){37, 99, 235, 255} : (Color){203, 213, 225, 255};
    float espessura = ativo ? 2.0f : 1.2f;

    DrawRectangleRounded(area, 0.15f, 6, (Color){248, 250, 252, 255});
    DrawRectangleRoundedLinesEx(area, 0.15f, 6, espessura, corBorda);

    // Exibe o texto digitado (e um cursor '|' se o campo estiver focado)
    const char *exibicao = ativo ? TextFormat("%s|", texto) : texto;
    DrawTextEx(fonte, exibicao, (Vector2){area.x + 12, area.y + 9}, 18, 1.0f, (Color){15, 23, 42, 255});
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

    // Paleta de cores
    Color corFundo     = (Color){241, 245, 249, 255}; // cinza claro
    Color corHeader    = (Color){15, 23, 42, 255}; // azul marinho
    Color corCard      = WHITE;
    Color corBorda     = (Color){203, 213, 225, 255};
    Color corTextoPrim = (Color){30, 41, 59, 255};
    Color corTextoSec  = (Color){100, 116, 139, 255};

    // Estado do Modal de Cadastro
    bool modalAberto = false;
    int campoAtivo = 0; // 0: Codigo | 1: Nome | 2: N1 | 3: N2 | 4: Freq
    char inCodigo[20] = "";
    char inNome[60]   = "";
    char inN1[10]     = "";
    char inN2[10]     = "";
    char inFreq[10]   = "";
    char msgErro[80]  = "";

    // Retangulos interativos (botoes e campos)
    Rectangle btnNovoRect       = {LARGURA - 435, 22, 185, 42};
    Rectangle boxCodigo         = {260, 185, 440, 38};
    Rectangle boxNome           = {260, 255, 440, 38};
    Rectangle boxN1             = {260, 325, 136, 38};
    Rectangle boxN2             = {412, 325, 136, 38};
    Rectangle boxFreq           = {564, 325, 136, 38};
    Rectangle btnCancelarRect   = {260, 415, 210, 44};
    Rectangle btnSalvarRect     = {490, 415, 210, 44};


    while (!WindowShouldClose()) {
        Vector2 mouse = GetMousePosition();
        bool clicou = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

        // --- 1. LOGICA DE INTERAÇÃO (INPUTS E CLIQUES) ---
        if (!modalAberto) {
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
        } else {
            // Alterna foco ao clicar nos campos
            if (clicou) {
                if (CheckCollisionPointRec(mouse, boxCodigo))       campoAtivo = 0;
                else if (CheckCollisionPointRec(mouse, boxNome))    campoAtivo = 1;
                else if (CheckCollisionPointRec(mouse, boxN1))      campoAtivo = 2;
                else if (CheckCollisionPointRec(mouse, boxN2))      campoAtivo = 3;
                else if (CheckCollisionPointRec(mouse, boxFreq))    campoAtivo = 4; 
            }

            // Alterna foco com TAB
            if (IsKeyPressed(KEY_TAB)) {
                campoAtivo = (campoAtivo + 1) % 5;
            }

            // Atualiza o buffer do campo focado no momento
            if (campoAtivo == 0)      atualizarCampoTexto(inCodigo, sizeof(inCodigo), false);
            else if (campoAtivo == 1) atualizarCampoTexto(inNome, sizeof(inNome), false);
            else if (campoAtivo == 2) atualizarCampoTexto(inN1, sizeof(inN1), true);
            else if (campoAtivo == 3) atualizarCampoTexto(inN2, sizeof(inN2), true);
            else if (campoAtivo == 4) atualizarCampoTexto(inFreq, sizeof(inFreq), true);

            // Botao Cancelar (ou tecla ESC)
            if ((clicou && CheckCollisionPointRec(mouse, btnCancelarRect)) || IsKeyPressed(KEY_ESCAPE)) {
                modalAberto = false;
            }

            // Botao Salvar Disciplina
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

                    // Limita valores dentro das faixas válidas
                    if (nova.nota1 < 0) nova.nota1 = 0;
                    if (nova.nota1 > 10) nova.nota1 = 10;
                    if (nova.nota2 < 0) nova.nota2 = 0;
                    if (nova.nota2 > 10) nova.nota2 = 10;
                    if (nova.frequencia < 0) nova.frequencia = 0;
                    if (nova.frequencia > 100) nova.frequencia = 100;

                    // Processa regra de negócio e persiste no boletim.bin
                    calcularSituacao(&nova);
                    boletim[total] = nova;
                    total++;
                    salvarBoletim(boletim, total);

                    modalAberto = false;
                }
            }
        }

        // --- 2. RENDERIZAÇÃO DA TELA ---
        float crGeral = calcularCRGeral(boletim, total);

        BeginDrawing();
            ClearBackground(corFundo);

            // Header
            DrawRectangle(0, 0, LARGURA, 85, corHeader);
            DrawTextEx(fonte, "Gerenciador Academico - ADS", (Vector2){35, 20}, 26, 1.0f, WHITE);
            DrawTextEx(fonte, TextFormat("Disciplinas matriculadas: %d", total), (Vector2){35, 52}, 16, 1.0f, (Color){148, 163, 184, 255});

            // Botão "+ Nova Disciplina"
            Color corBtnNovo = CheckCollisionPointRec(mouse, btnNovoRect) && !modalAberto
                               ? (Color){59, 130, 246, 255}
                               : (Color){37, 99, 235, 255};
            DrawRectangleRounded(btnNovoRect, 0.2f, 8, corBtnNovo);
            DrawTextEx(fonte, "+ Nova Disciplina", (Vector2){btnNovoRect.x + 22, btnNovoRect.y + 11}, 18, 1.0f, WHITE);

            // Card CR Geral
            DrawRectangleRounded((Rectangle){LARGURA - 235, 18, 200, 50}, 0.2f, 8, (Color){30, 41, 59, 255});
            DrawTextEx(fonte, TextFormat("CR Geral: %.2f", crGeral), (Vector2){LARGURA - 210, 32}, 22, 1.0f, (Color){56, 189, 248, 255});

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
                           (Vector2){460, cardY + 27}, 18, 1.0f, corTextoSec);

                DrawTextEx(fonte, TextFormat("%.2f", boletim[i].media), (Vector2){720, cardY + 23}, 24, 1.0f, corTextoPrim);

                Color corBadge = obterCorStatus(boletim[i].status);
                Rectangle badgeRect = {785, cardY + 21, 125, 32};
                DrawRectangleRounded(badgeRect, 0.3f, 8, corBadge);
                DrawTextEx(fonte, boletim[i].status, (Vector2){797, cardY + 28}, 15, 1.0f, WHITE);
            }

            // Sobreposição do Modal de Cadastro (quando ativo)
            if (modalAberto) {
                DrawRectangle(0, 0, LARGURA, ALTURA, (Color){15, 23, 42, 160});
                DrawRectangleRounded((Rectangle){230, 120, 500, 370}, 0.08f, 8, WHITE);

                DrawTextEx(fonte, "Cadastrar Nova Disciplina", (Vector2){260, 136}, 22, 1.0f, corTextoPrim);

                desenharInput(fonte, "Codigo (ex: D1341T01)", inCodigo, boxCodigo, campoAtivo == 0);
                desenharInput(fonte, "Nome da Disciplina", inNome, boxNome, campoAtivo == 1);
                desenharInput(fonte, "Nota 1 (0-10)", inN1, boxN1, campoAtivo == 2);
                desenharInput(fonte, "Nota 2 (0-10)", inN2, boxN2, campoAtivo == 3);
                desenharInput(fonte, "Frequencia (%)", inFreq, boxFreq, campoAtivo == 4);

                if (strlen(msgErro) > 0) {
                    DrawTextEx(fonte, msgErro, (Vector2){260, 375}, 15, 1.0f, (Color){220, 38, 38, 255});
                }

                // Botão Cancelar
                DrawRectangleRounded(btnCancelarRect, 0.18f, 8, (Color){226, 232, 240, 255});
                DrawTextEx(fonte, "Cancelar", (Vector2){btnCancelarRect.x + 68, btnCancelarRect.y + 12}, 18, 1.0f, corTextoPrim);

                // Botão Salvar
                DrawRectangleRounded(btnSalvarRect, 0.18f, 8, (Color){22, 163, 74, 255});
                DrawTextEx(fonte, "Salvar Disciplina", (Vector2){btnSalvarRect.x + 35, btnSalvarRect.y + 12}, 18, 1.0f, WHITE);
            }

        EndDrawing();
    }

    UnloadFont(fonte);
    CloseWindow();
    return 0;
}