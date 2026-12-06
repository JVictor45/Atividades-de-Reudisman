#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#ifdef _WIN32
#include <windows.h>
#endif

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

/* Um arquivo guarda fila e historico juntos, apenas com seus dados. */
int salvar(const Atendimento *estado) {
    FILE *arquivo = fopen("atendimento.tmp", "wb");
    if (!arquivo) return 0;
    int ok = 1;
    for (const NoJogador *no = estado->fila.inicio; ok && no; no = no->proximo)
        ok = fputc('J', arquivo) != EOF &&
             fwrite(&no->jogador, sizeof no->jogador, 1, arquivo) == 1;
    for (const NoAcao *no = estado->pilha.topo; ok && no; no = no->proximo)
        ok = fputc('A', arquivo) != EOF &&
             fwrite(&no->acao, sizeof no->acao, 1, arquivo) == 1;
    if (ok) ok = fputc('F', arquivo) != EOF;
    if (fclose(arquivo) != 0) ok = 0;
#ifdef _WIN32
    if (ok && MoveFileExA("atendimento.tmp", "atendimento.bin", MOVEFILE_REPLACE_EXISTING))
        return 1;
#else
    if (ok && rename("atendimento.tmp", "atendimento.bin") == 0) return 1;
#endif
    remove("atendimento.tmp");
    return 0;
}

/* So troca o estado atual depois de ler e validar o arquivo inteiro. */
int carregar(Atendimento *estado) {
    FILE *arquivo = fopen("atendimento.bin", "rb");
    if (!arquivo) {
        if (errno != ENOENT) return 0;
        limpar(estado);
        return 1;
    }
    Atendimento novo = {0};
    int tipo;
    int ok = 1;
    while (ok && (tipo = fgetc(arquivo)) != 'F') {
        if (tipo == 'J') {
            Jogador jogador;
            ok = fread(&jogador, sizeof jogador, 1, arquivo) == 1 &&
                 jogador.nome[0] && memchr(jogador.nome, 0, sizeof jogador.nome) &&
                 enqueue(&novo.fila, jogador);
        } else if (tipo == 'A') {
            Acao acao;
            ok = fread(&acao, sizeof acao, 1, arquivo) == 1 &&
                 acao.descricao[0] && memchr(acao.descricao, 0, sizeof acao.descricao) &&
                 push(&novo.pilha, acao);
        } else {
            ok = 0;
        }
    }
    if (ok && (fgetc(arquivo) != EOF || ferror(arquivo))) ok = 0;
    if (fclose(arquivo) != 0) ok = 0;
    if (!ok) {
        limpar(&novo);
        return 0;
    }
    inverter_pilha(&novo.pilha);
    limpar(estado);
    *estado = novo;
    return 1;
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
    if (!carregar(&estado)) puts("Falha ao ler o arquivo de atendimento.");

    char opcao[32];
    for (;;) {
        puts("\n1 Cadastrar | 2 Consultar proximo | 3 Atender | 4 Auditar");
        puts("5 Salvar | 6 Carregar | 0 Sair");
        int leitura = ler_linha(opcao, sizeof opcao);
        if (leitura == 0) break;
        if (leitura < 0 || strlen(opcao) != 1) {
            puts("Opcao invalida.");
            continue;
        }
        if (opcao[0] == '0') {
            puts("Salvar antes de sair? (s/n)");
            char resposta[16];
            if (ler_linha(resposta, sizeof resposta) == 1 &&
                (!strcmp(resposta, "s") || !strcmp(resposta, "S")) && !salvar(&estado)) {
                puts("Falha ao salvar. O programa permanece aberto.");
                continue;
            }
            break;
        }
        switch (opcao[0]) {
            case '1': {
                Jogador jogador = {0};
                printf("Nome: ");
                if (ler_linha(jogador.nome, sizeof jogador.nome) != 1 || !jogador.nome[0])
                    puts("Nome invalido.");
                else if (!enqueue(&estado.fila, jogador)) puts("Falha ao cadastrar.");
                else puts("Jogador cadastrado.");
                break;
            }
            case '2': {
                Jogador jogador;
                if (front(&estado.fila, &jogador)) printf("Proximo: %s\n", jogador.nome);
                else puts("Fila vazia.");
                break;
            }
            case '3':
                atender(&estado);
                break;
            case '4':
                puts("Fila, do inicio ao fim:");
                exibir_fila(&estado.fila);
                puts("Historico, do topo a base:");
                exibir_pilha(&estado.pilha);
                break;
            case '5':
                puts(salvar(&estado) ? "Estado salvo." : "Falha ao salvar.");
                break;
            case '6':
                puts(carregar(&estado) ? "Estado carregado." : "Falha ao carregar.");
                break;
            default:
                puts("Opcao invalida.");
        }
    }
    limpar(&estado);
    return EXIT_SUCCESS;
}
