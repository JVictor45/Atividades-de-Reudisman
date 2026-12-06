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

int main(void) {
    Pilha pilha = {NULL};
    const char *caminho = "historico.bin";
    int ok = carregar_pilha(&pilha, caminho) &&
             push(&pilha, (Acao){"Abrir chamado"}) &&
             push(&pilha, (Acao){"Verificar problema"});
    if (ok) {
        puts("Ordem original:");
        exibir_pilha(&pilha);
        inverter_pilha(&pilha);
        puts("Ordem invertida:");
        exibir_pilha(&pilha);
        ok = salvar_pilha(&pilha, caminho);
    }
    limpar_pilha(&pilha);
    if (ok) ok = carregar_pilha(&pilha, caminho);
    if (ok) {
        puts("Ordem restaurada:");
        exibir_pilha(&pilha);
    }
    limpar_pilha(&pilha);
    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
