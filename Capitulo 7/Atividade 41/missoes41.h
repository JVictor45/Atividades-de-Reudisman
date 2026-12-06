#ifndef MISSOES41_H
#define MISSOES41_H

#include <stddef.h>

typedef struct {
    int id;
    char nome[64];
    int prioridade;
} Missao;

/* Cria uma missão. */
Missao criar_missao(int id, const char *nome, int prioridade);
/* Exibe os dados de uma missão. */
void exibir_missao(Missao missao);

#endif
