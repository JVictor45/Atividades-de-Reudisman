#include "missoes41.h"
#include <stdio.h>

Missao criar_missao(int id, const char *nome, int prioridade) {
    Missao missao = { .id = id, .prioridade = prioridade };
    if (nome) snprintf(missao.nome, sizeof missao.nome, "%s", nome);
    return missao;
}

void exibir_missao(Missao missao) {
    printf("ID %d | %s | prioridade %d\n", missao.id, missao.nome, missao.prioridade);
}
