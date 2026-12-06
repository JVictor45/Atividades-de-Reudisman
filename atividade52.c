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

int pop(Pilha *pilha, Acao *saida) {
    NoAcao *no = pilha->topo;
    if (!no) return 0;
    if (saida) *saida = no->acao;
    pilha->topo = no->proximo;
    free(no);
    return 1;
}

void exibir_pilha(const Pilha *pilha) {
    if (!pilha->topo) puts("Pilha vazia.");
    for (const NoAcao *no = pilha->topo; no; no = no->proximo)
        puts(no->acao.descricao);
}

void limpar_pilha(Pilha *pilha) {
    while (pop(pilha, NULL)) {}
}

int main(void) {
    Pilha pilha = { NULL };
    Acao removida;

    puts("Teste 1: pilha vazia");
    exibir_pilha(&pilha);
    if (pop(&pilha, &removida)) return EXIT_FAILURE;
    puts("Nada para remover.");

    puts("\nTeste 2: um elemento");
    if (!push(&pilha, (Acao){"Abrir chamado"})) goto erro;
    exibir_pilha(&pilha);
    if (!pop(&pilha, &removida)) goto erro;
    printf("Removida: %s\n", removida.descricao);
    exibir_pilha(&pilha);

    puts("\nTeste 3: varios elementos");
    if (!push(&pilha, (Acao){"Receber jogador"}) ||
        !push(&pilha, (Acao){"Verificar problema"}) ||
        !push(&pilha, (Acao){"Concluir atendimento"})) goto erro;
    exibir_pilha(&pilha);
    while (pop(&pilha, &removida))
        printf("Removida: %s\n", removida.descricao);
    exibir_pilha(&pilha);
    return EXIT_SUCCESS;

erro:
    limpar_pilha(&pilha);
    fputs("Falha no teste da pilha.\n", stderr);
    return EXIT_FAILURE;
}
