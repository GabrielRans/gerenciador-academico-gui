#ifndef BOLETIM_H
#define BOLETIM_H

#define MAX_DISCIPLINAS 20

typedef struct {
    char codigo[20];
    char nome[60];
    float nota1;
    float nota2;
    float media;
    int frequencia;
    char status[25];
} Disciplina;

void calcularSituacao(Disciplina *d);

#endif