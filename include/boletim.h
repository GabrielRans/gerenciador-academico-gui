#ifndef BOLETIM_H
#define BOLETIM_H

#define MAX_DISCIPLINAS 20
#define ARQUIVO_DADOS "boletim.bin"

typedef struct {
    char codigo[20];
    char nome[60];
    float nota1;
    float nota2;
    float media;
    int frequencia;
    char status[25];
} Disciplina;

// Regra de negócio
void calcularSituacao(Disciplina *d);

// Persistência em disco
void salvarBoletim(const Disciplina lista[], int total);
void carregarBoletim(Disciplina lista[], int *total);

// Algoritmos de manipulação do vetor (Bloco 6)
void ordenarPorMedia(Disciplina lista[], int total);
void removerDisciplina(Disciplina lista[], int *total, int indice);

#endif