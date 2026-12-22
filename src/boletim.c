#include <string.h>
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