#include "missoes43.h"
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
    destruir_lista(lista);
    return 0;

erro:
    fputs("Falha na operacao.\n", stderr);
    destruir_lista(lista);
    return 1;
}
