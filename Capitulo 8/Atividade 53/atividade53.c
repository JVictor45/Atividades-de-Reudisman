#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

typedef struct {
    char descricao[96];
} Acao;

typedef struct NoAcao {
    Acao acao;
    struct NoAcao *proximo;
} NoAcao;

typedef struct {
    NoAcao *topo;
} Pilha;

int push(Pilha *pilha, Acao acao) {
    NoAcao *novo = malloc(sizeof *novo);
    if (!novo) return 0;
    novo->acao = acao;
    novo->proximo = pilha->topo;
    pilha->topo = novo;
    return 1;
}

int pilha_vazia(const Pilha *pilha) {
    return pilha->topo == NULL;
}

int peek(const Pilha *pilha, Acao *saida) {
    if (pilha_vazia(pilha)) return 0;
    *saida = pilha->topo->acao;
    return 1;
}

int pop(Pilha *pilha, Acao *saida) {
    NoAcao *no = pilha->topo;
    if (pilha_vazia(pilha)) return 0;
    if (saida) *saida = no->acao;
    pilha->topo = no->proximo;
    free(no);
    return 1;
}

void exibir_pilha(const Pilha *pilha) {
    if (pilha_vazia(pilha)) puts("Pilha vazia.");
    for (const NoAcao *no = pilha->topo; no; no = no->proximo)
        puts(no->acao.descricao);
}

void limpar_pilha(Pilha *pilha) {
    while (pop(pilha, NULL)) {}
}

int main(void) {
    Pilha pilha = {NULL};
    Acao topo;
    if (!pilha_vazia(&pilha) || peek(&pilha, &topo)) return EXIT_FAILURE;
    if (!push(&pilha, (Acao){"Abrir chamado"}) ||
        !push(&pilha, (Acao){"Verificar problema"})) {
        limpar_pilha(&pilha);
        return EXIT_FAILURE;
    }
    puts("Antes da consulta:");
    exibir_pilha(&pilha);
    int ok = peek(&pilha, &topo);
    if (ok) printf("Topo: %s\n", topo.descricao);
    puts("Depois da consulta:");
    exibir_pilha(&pilha);
    limpar_pilha(&pilha);
    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
