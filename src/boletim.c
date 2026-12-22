#include <string.h>
#include <stdio.h>

#include "boletim.h"

void calcularSituacao(Disciplina *d) {
    d->media = (d->nota1 + d->nota2) / 2.0f;

    if (d->frequencia < 75) {
        strcpy(d->status, "Reprovado (Falta)");
    } else if (d->media >= 6.0f) {
        strcpy(d->status, "Aprovado");
    } else if (d->media >= 4.0f) {
        strcpy(d->status, "Recuperacao");
    } else {
        strcpy(d->status, "Reprovado (Nota)");
    }
}

void salvarBoletim(const Disciplina lista[], int total) {
    FILE *arquivo = fopen(ARQUIVO_DADOS, "wb");
    if (arquivo == NULL) {
        return;
    }

    fwrite(&total, sizeof(int), 1, arquivo);
    if (total > 0) {
        fwrite(lista, sizeof(Disciplina), total, arquivo);
    }

    fclose(arquivo);
}

void carregarBoletim(Disciplina lista[], int *total) {
    FILE *arquivo = fopen(ARQUIVO_DADOS, "rb");
    if (arquivo == NULL) {
        *total = 0;
        return;
    }

    if (fread(total, sizeof(int), 1, arquivo) == 1 && *total > 0) {
        if (*total > MAX_DISCIPLINAS) {
            *total = MAX_DISCIPLINAS;
        }
        fread(lista, sizeof(Disciplina), *total, arquivo);
    } else {
        *total = 0;
    }

    fclose(arquivo);
}