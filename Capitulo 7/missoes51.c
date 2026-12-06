#include "missoes51.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

typedef struct No {
    Missao missao;
    struct No *proximo;
} No;

struct Lista {
    No *inicio;
};

static No *localizar(const Lista *lista, int id) {
    No *no = lista->inicio;
    while (no && no->missao.id != id) no = no->proximo;
    return no;
}

static int missao_valida(Missao missao) {
    return missao.id > 0 && missao.prioridade >= 0 && missao.nome[0] &&
           memchr(missao.nome, 0, sizeof missao.nome) &&
           !strpbrk(missao.nome, "\r\n");
}

static int inserir_em(Lista *lista, No **elo, Missao missao) {
    if (!missao_valida(missao) || localizar(lista, missao.id)) return 0;
    No *novo = malloc(sizeof *novo);
    if (!novo) return 0;
    novo->missao = missao;
    novo->proximo = *elo;
    *elo = novo;
    return 1;
}

static void limpar_nos(Lista *lista) {
    No *no = lista->inicio;
    while (no) {
        No *proximo = no->proximo;
        free(no);
        no = proximo;
    }
    lista->inicio = NULL;
}

static int remover_em(No **elo, Missao *removida) {
    No *no = *elo;
    if (!no) return 0;
    if (removida) *removida = no->missao;
    *elo = no->proximo;
    free(no);
    return 1;
}

Missao criar_missao(int id, const char *nome, int prioridade) {
    Missao missao = { .id = id, .prioridade = prioridade };
    if (nome) snprintf(missao.nome, sizeof missao.nome, "%s", nome);
    return missao;
}

void exibir_missao(Missao missao) {
    printf("ID %d | %s | prioridade %d\n", missao.id, missao.nome, missao.prioridade);
}

Lista *criar_lista(void) {
    Lista *lista = malloc(sizeof *lista);
    if (lista) lista->inicio = NULL;
    return lista;
}

void destruir_lista(Lista *lista) {
    if (!lista) return;
    limpar_nos(lista);
    free(lista);
}

int inserir_inicio(Lista *lista, Missao missao) {
    return inserir_em(lista, &lista->inicio, missao);
}

void exibir_lista(const Lista *lista) {
    if (!lista->inicio) puts("Lista vazia.");
    for (const No *no = lista->inicio; no; no = no->proximo)
        exibir_missao(no->missao);
}

int inserir_fim(Lista *lista, Missao missao) {
    No **fim = &lista->inicio;
    while (*fim) fim = &(*fim)->proximo;
    return inserir_em(lista, fim, missao);
}

int buscar(const Lista *lista, int id, Missao *resultado) {
    const No *no = localizar(lista, id);
    if (!no) return 0;
    if (resultado) *resultado = no->missao;
    return 1;
}

int inserir_apos(Lista *lista, int id, Missao missao) {
    No *no = localizar(lista, id);
    return no && inserir_em(lista, &no->proximo, missao);
}

int inserir_antes(Lista *lista, int id, Missao missao) {
    No *anterior = NULL;
    No *atual = lista->inicio;
    while (atual && atual->missao.id != id) {
        anterior = atual;
        atual = atual->proximo;
    }
    if (!atual) return 0;
    return inserir_em(lista, anterior ? &anterior->proximo : &lista->inicio, missao);
}

int remover_inicio(Lista *lista, Missao *removida) {
    return remover_em(&lista->inicio, removida);
}

int remover_fim(Lista *lista, Missao *removida) {
    No **elo = &lista->inicio;
    while (*elo && (*elo)->proximo) elo = &(*elo)->proximo;
    return remover_em(elo, removida);
}

int remover_id(Lista *lista, int id, Missao *removida) {
    No **elo = &lista->inicio;
    while (*elo && (*elo)->missao.id != id) elo = &(*elo)->proximo;
    return remover_em(elo, removida);
}

int remover_apos(Lista *lista, int id, Missao *removida) {
    No *no = localizar(lista, id);
    return no && remover_em(&no->proximo, removida);
}

int remover_antes(Lista *lista, int id, Missao *removida) {
    No **elo_anterior = NULL;
    No **elo_atual = &lista->inicio;
    while (*elo_atual && (*elo_atual)->missao.id != id) {
        elo_anterior = elo_atual;
        elo_atual = &(*elo_atual)->proximo;
    }
    return *elo_atual && elo_anterior && remover_em(elo_anterior, removida);
}

void limpar_lista(Lista *lista) {
    limpar_nos(lista);
}

int alterar(Lista *lista, int id, Missao dados) {
    No *no = localizar(lista, id);
    if (!no) return 0;
    dados.id = id;
    if (!missao_valida(dados)) return 0;
    no->missao = dados;
    return 1;
}

size_t tamanho(const Lista *lista) {
    size_t total = 0;
    for (const No *no = lista->inicio; no; no = no->proximo) ++total;
    return total;
}

int inserir_lote(Lista *lista, const Missao *missoes, size_t quantidade) {
    if (!missoes || quantidade == 0) return 0;
    No **inicio_lote = &lista->inicio;
    while (*inicio_lote) inicio_lote = &(*inicio_lote)->proximo;
    No **fim = inicio_lote;
    for (size_t i = 0; i < quantidade; ++i) {
        if (!inserir_em(lista, fim, missoes[i])) {
            Lista lote = { *inicio_lote };
            *inicio_lote = NULL;
            limpar_nos(&lote);
            return 0;
        }
        fim = &(*fim)->proximo;
    }
    return 1;
}

void ordenar(Lista *lista) {
    /* Troca os dados completos dos nós, preservando seus enlaces. */
    for (No *a = lista->inicio; a; a = a->proximo) {
        for (No *b = a->proximo; b; b = b->proximo) {
            if (b->missao.prioridade > a->missao.prioridade ||
                (b->missao.prioridade == a->missao.prioridade && b->missao.id < a->missao.id)) {
                Missao temp = a->missao;
                a->missao = b->missao;
                b->missao = temp;
            }
        }
    }
}

int salvar(const Lista *lista, const char *caminho) {
    FILE *arquivo = fopen(caminho, "w");
    if (!arquivo) return 0;
    int ok = 1;
    for (const No *no = lista->inicio; no; no = no->proximo) {
        if (fprintf(arquivo, "%d %d %s\n", no->missao.id,
                    no->missao.prioridade, no->missao.nome) < 0) {
            ok = 0;
            break;
        }
    }
    return fclose(arquivo) == 0 && ok;
}

int carregar(Lista *lista, const char *caminho) {
    FILE *arquivo = fopen(caminho, "r");
    if (!arquivo) {
        if (errno != ENOENT) return 0;
        limpar_lista(lista);
        return 1;
    }
    Lista nova = { NULL };
    char linha[128];
    int ok = 1;
    while (fgets(linha, sizeof linha, arquivo)) {
        char *fim;
        errno = 0;
        long id = strtol(linha, &fim, 10);
        if (fim == linha || *fim != ' ' || errno || id < 1 || id > INT_MAX) {
            ok = 0;
            break;
        }
        char *campo = fim + 1;
        long prioridade = strtol(campo, &fim, 10);
        if (fim == campo || *fim != ' ' || errno || prioridade < 0 || prioridade > INT_MAX) {
            ok = 0;
            break;
        }
        char *nome = fim + 1;
        char *quebra = strchr(nome, '\n');
        if ((!quebra && !feof(arquivo)) || (quebra && quebra[1])) {
            ok = 0;
            break;
        }
        if (quebra) *quebra = 0;
        if (!*nome || strlen(nome) >= sizeof ((Missao){0}).nome ||
            !inserir_fim(&nova, criar_missao((int)id, nome, (int)prioridade))) {
            ok = 0;
            break;
        }
    }
    if (ferror(arquivo)) ok = 0;
    if (fclose(arquivo) != 0) ok = 0;
    if (!ok) {
        limpar_lista(&nova);
        return 0;
    }
    limpar_lista(lista);
    lista->inicio = nova.inicio;
    return 1;
}
