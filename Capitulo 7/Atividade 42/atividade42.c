#include "missoes42.h"
#include <stdio.h>

int main(void) {
    Lista *lista = criar_lista();
    if (!lista) {
        fputs("Falha ao criar lista.\n", stderr);
        return 1;
    }
    if (!inserir_inicio(lista, criar_missao(1, "Explorar ruinas", 2))) goto erro;
    puts("Missao inserida no inicio.");
    destruir_lista(lista);
    return 0;

erro:
    fputs("Falha na operacao.\n", stderr);
    destruir_lista(lista);
    return 1;
}
