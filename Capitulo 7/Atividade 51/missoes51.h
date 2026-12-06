#ifndef MISSOES51_H
#define MISSOES51_H

#include <stddef.h>

typedef struct {
    int id;
    char nome[64];
    int prioridade;
} Missao;

typedef struct Lista Lista;

/* Cria uma missão. */
Missao criar_missao(int id, const char *nome, int prioridade);
/* Exibe os dados de uma missão. */
void exibir_missao(Missao missao);
/* Cria uma lista vazia. Retorna NULL se faltar memória. */
Lista *criar_lista(void);
/* Libera a lista e seus nós. */
void destruir_lista(Lista *lista);
/* Insere no início. Retorna 1 em caso de sucesso. */
int inserir_inicio(Lista *lista, Missao missao);
/* Percorre e exibe a lista sem modificá-la. */
void exibir_lista(const Lista *lista);
/* Insere no fim, preservando a ordem dos nós existentes. */
int inserir_fim(Lista *lista, Missao missao);
/* Copia a missão encontrada se resultado for fornecido. */
int buscar(const Lista *lista, int id, Missao *resultado);
/* Insere após o ID de referência. Retorna 0 se houver falha. */
int inserir_apos(Lista *lista, int id, Missao missao);
/* Insere antes da referência. Preserva a lista se o ID não existir. */
int inserir_antes(Lista *lista, int id, Missao missao);
/* Remove o primeiro nó e copia seus dados se solicitado. */
int remover_inicio(Lista *lista, Missao *removida);
/* Remove o último nó. Retorna 0 se a lista estiver vazia. */
int remover_fim(Lista *lista, Missao *removida);
/* Remove a primeira missão com o ID informado. */
int remover_id(Lista *lista, int id, Missao *removida);
/* Remove o sucessor da referência, quando houver. */
int remover_apos(Lista *lista, int id, Missao *removida);
/* Remove o antecessor da referência, quando houver. */
int remover_antes(Lista *lista, int id, Missao *removida);
/* Libera todos os nós. Pode ser chamada com lista vazia. */
void limpar_lista(Lista *lista);
/* Altera nome e prioridade, preservando o ID original. */
int alterar(Lista *lista, int id, Missao dados);
/* Conta os nós sem modificar a lista. */
size_t tamanho(const Lista *lista);
/* Acrescenta na ordem do vetor. Em caso de erro, desfaz o lote. */
int inserir_lote(Lista *lista, const Missao *missoes, size_t quantidade);
/* Ordena por prioridade decrescente e, nos empates, ID crescente. */
void ordenar(Lista *lista);
/* Grava somente os dados em texto, na ordem atual. */
int salvar(const Lista *lista, const char *caminho);
/* Substitui a lista após leitura válida. Arquivo ausente equivale a lista vazia. */
int carregar(Lista *lista, const char *caminho);

#endif
