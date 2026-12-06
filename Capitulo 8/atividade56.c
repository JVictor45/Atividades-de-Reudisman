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

void inverter_pilha(Pilha *pilha) {
    NoAcao *atual = pilha->topo;
    pilha->topo = NULL;
    while (atual) {
        NoAcao *proximo = atual->proximo;
        atual->proximo = pilha->topo;
        pilha->topo = atual;
        atual = proximo;
    }
}

int salvar_pilha(const Pilha *pilha, const char *caminho) {
    FILE *arquivo = fopen(caminho, "wb");
    if (!arquivo) return 0;
    int ok = 1;
    for (const NoAcao *no = pilha->topo; ok && no; no = no->proximo)
        ok = fwrite(&no->acao, sizeof no->acao, 1, arquivo) == 1;
    if (fclose(arquivo) != 0) ok = 0;
    return ok;
}

int carregar_pilha(Pilha *pilha, const char *caminho) {
    FILE *arquivo = fopen(caminho, "rb");
    if (!arquivo) {
        if (errno != ENOENT) return 0;
        limpar_pilha(pilha);
        return 1;
    }
    Pilha nova = {NULL};
    Acao acao;
    int ok = 1;
    size_t lidos;
    while ((lidos = fread(&acao, 1, sizeof acao, arquivo)) == sizeof acao) {
        if (!memchr(acao.descricao, 0, sizeof acao.descricao) ||
            !push(&nova, acao)) {
            ok = 0;
            break;
        }
    }
    if (lidos != 0 || ferror(arquivo)) ok = 0;
    if (fclose(arquivo) != 0) ok = 0;
    if (!ok) {
        limpar_pilha(&nova);
        return 0;
    }
    inverter_pilha(&nova);
    limpar_pilha(pilha);
    *pilha = nova;
    return 1;
}

typedef struct {
    char nome[64];
} Jogador;

typedef struct NoJogador {
    Jogador jogador;
    struct NoJogador *proximo;
} NoJogador;

typedef struct {
    NoJogador *inicio;
    NoJogador *fim;
} Fila;

typedef struct {
    Fila fila;
    Pilha pilha;
} Atendimento;

int enqueue(Fila *fila, Jogador jogador) {
    NoJogador *novo = malloc(sizeof *novo);
    if (!novo) return 0;
    novo->jogador = jogador;
    novo->proximo = NULL;
    if (fila->fim) fila->fim->proximo = novo;
    else fila->inicio = novo;
    fila->fim = novo;
    return 1;
}

int fila_vazia(const Fila *fila) {
    return fila->inicio == NULL;
}

int front(const Fila *fila, Jogador *saida) {
    if (fila_vazia(fila)) return 0;
    *saida = fila->inicio->jogador;
    return 1;
}

int dequeue(Fila *fila) {
    NoJogador *no = fila->inicio;
    if (!no) return 0;
    fila->inicio = no->proximo;
    if (!fila->inicio) fila->fim = NULL;
    free(no);
    return 1;
}

void exibir_fila(const Fila *fila) {
    if (fila_vazia(fila)) puts("Fila vazia.");
    for (const NoJogador *no = fila->inicio; no; no = no->proximo)
        puts(no->jogador.nome);
}

void limpar(Atendimento *estado) {
    while (dequeue(&estado->fila)) {}
    limpar_pilha(&estado->pilha);
}

int ler_linha(char *texto, int capacidade) {
    if (!fgets(texto, capacidade, stdin)) return 0;
    size_t n = strcspn(texto, "\n");
    if (texto[n] == '\n') {
        texto[n] = 0;
        return 1;
    }
    int caractere = getchar();
    if (caractere == '\n' || caractere == EOF) return 1;
    while ((caractere = getchar()) != '\n' && caractere != EOF) {}
    return -1;
}

void atender(Atendimento *estado) {
    Jogador jogador;
    if (!front(&estado->fila, &jogador)) {
        puts("Fila vazia.");
        return;
    }
    printf("Atender %s? (s/n): ", jogador.nome);
    char resposta[16];
    if (ler_linha(resposta, sizeof resposta) != 1 ||
        (strcmp(resposta, "s") && strcmp(resposta, "S"))) {
        puts("Atendimento cancelado.");
        return;
    }

    /* Reserva o registro primeiro para preservar a fila se malloc falhar. */
    Acao acao = {0};
    snprintf(acao.descricao, sizeof acao.descricao, "Atendimento concluido: %s", jogador.nome);
    if (!push(&estado->pilha, acao)) {
        puts("Falha ao registrar. Jogador continua na fila.");
        return;
    }
    dequeue(&estado->fila);
    puts("Fila atual:");
    exibir_fila(&estado->fila);
    Acao topo;
    if (peek(&estado->pilha, &topo))
        printf("Topo do historico: %s\n", topo.descricao);
}

int main(void) {
    Atendimento estado = {0};
    int ok = enqueue(&estado.fila, (Jogador){"Ana"}) &&
             enqueue(&estado.fila, (Jogador){"Bia"});
    if (ok) {
        puts("Fila antes do atendimento:");
        exibir_fila(&estado.fila);
        atender(&estado);
        puts("Fila e historico ao final:");
        exibir_fila(&estado.fila);
        exibir_pilha(&estado.pilha);
    }
    limpar(&estado);
    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
