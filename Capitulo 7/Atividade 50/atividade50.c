#include "missoes50.h"
#include <stdio.h>

int main(void) {
    Lista *lista = criar_lista();
    if (!lista) {
        fputs("Falha ao criar lista.\n", stderr);
        return 1;
    }
    if (!inserir_inicio(lista, criar_missao(1, "Explorar ruinas", 2))) goto erro;
    puts("Missao inserida no inicio.");
    if (!inserir_fim(lista, criar_missao(2, "Guardar mapa", 1))) goto erro;
    if (!inserir_inicio(lista, criar_missao(3, "Encontrar guia", 3))) goto erro;
    exibir_lista(lista);
    Missao encontrada;
    if (!buscar(lista, 2, &encontrada)) goto erro;
    exibir_missao(encontrada);
    if (!inserir_apos(lista, 2, criar_missao(4, "Voltar ao acampamento", 2))) goto erro;
    exibir_lista(lista);
    Missao removida;
    if (!inserir_antes(lista, 3, criar_missao(5, "Preparar mochila", 2))) goto erro;
    if (!remover_inicio(lista, &removida)) goto erro;
    exibir_missao(removida);
    Lista *unica = criar_lista();
    if (!unica) goto erro;
    int ok = inserir_inicio(unica, removida) && remover_inicio(unica, NULL) && !remover_inicio(unica, NULL);
    destruir_lista(unica);
    if (!ok) goto erro;
    if (remover_id(lista, 999, NULL)) goto erro;
    puts("ID 999 nao encontrado.");
    if (!remover_fim(lista, &removida)) goto erro;
    exibir_missao(removida);
    exibir_lista(lista);
    if (!remover_id(lista, 3, &removida)) goto erro;
    exibir_missao(removida);
    exibir_lista(lista);
    if (remover_antes(lista, 1, NULL) || remover_apos(lista, 2, NULL)) goto erro;
    if (!inserir_fim(lista, criar_missao(6, "Abrir passagem", 3))) goto erro;
    if (!remover_antes(lista, 2, &removida)) goto erro;
    exibir_missao(removida);
    if (!remover_apos(lista, 2, &removida)) goto erro;
    exibir_missao(removida);
    exibir_lista(lista);
    if (!alterar(lista, 2, criar_missao(99, "Atualizar mapa", 4))) goto erro;
    exibir_lista(lista);
    limpar_lista(lista);
    limpar_lista(lista);
    exibir_lista(lista);
    Missao lote[] = { criar_missao(9, "Revisar relatorio", 2), criar_missao(8, "Entregar mapa", 2), criar_missao(10, "Ajudar equipe", 4) };
    printf("Antes: %zu\n", tamanho(lista));
    if (!inserir_lote(lista, lote, sizeof lote / sizeof lote[0])) goto erro;
    printf("Depois: %zu\n", tamanho(lista));
    exibir_lista(lista);
    ordenar(lista);
    exibir_lista(lista);
    if (!salvar(lista, "missoes.txt")) goto erro;
    destruir_lista(lista);
    return 0;

erro:
    fputs("Falha na operacao.\n", stderr);
    destruir_lista(lista);
    return 1;
}
