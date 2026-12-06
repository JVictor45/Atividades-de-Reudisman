#include "missoes51.h"
#include <stdio.h>
#include <string.h>

int main(void) {
    Lista *lista = criar_lista();
    if (!lista) {
        fputs("Falha ao criar lista.\n", stderr);
        return 1;
    }
    const char *caminho = "missoes.txt";
    if (!carregar(lista, caminho)) goto erro;
    char entrada[32];
    for (;;) {
        puts("\n1 Listar | 2 Adicionar exemplo | 3 Ordenar | 4 Salvar | 5 Carregar | 0 Sair");
        if (!fgets(entrada, sizeof entrada, stdin) || strcmp(entrada, "0\n") == 0) break;
        if (strcmp(entrada, "1\n") == 0) exibir_lista(lista);
        else if (strcmp(entrada, "2\n") == 0) {
            int id = 1;
            while (buscar(lista, id, NULL)) ++id;
            puts(inserir_fim(lista, criar_missao(id, "Explorar ruinas", 2)) ? "Inserida." : "Falha ao inserir.");
        } else if (strcmp(entrada, "3\n") == 0) ordenar(lista);
        else if (strcmp(entrada, "4\n") == 0) puts(salvar(lista, caminho) ? "Salvo." : "Erro ao salvar.");
        else if (strcmp(entrada, "5\n") == 0) puts(carregar(lista, caminho) ? "Carregado." : "Erro ao carregar.");
        else puts("Opcao invalida.");
    }
    destruir_lista(lista);
    return 0;

erro:
    fputs("Falha na operacao.\n", stderr);
    destruir_lista(lista);
    return 1;
}
