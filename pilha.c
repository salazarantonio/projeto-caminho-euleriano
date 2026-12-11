#include "pilha.h"
#include <stdint.h>
#include <stdlib.h>

struct Pilha {
    int quantidade;
    int limite;
    int itens[];
};

Pilha *pilha_nova(int limite) {
    if (limite <= 0 || (size_t)limite > (SIZE_MAX - sizeof(Pilha)) / sizeof(int))
        return NULL;
    Pilha *p = malloc(sizeof *p + (size_t)limite * sizeof(int));
    if (p) {
        p->quantidade = 0;
        p->limite = limite;
    }
    return p;
}

void pilha_destruir(Pilha *p) {
    free(p);
}

bool pilha_inserir(Pilha *p, int valor) {
    if (p->quantidade == p->limite) return false;
    p->itens[p->quantidade++] = valor;
    return true;
}

bool pilha_consultar(const Pilha *p, int *valor) {
    if (p->quantidade == 0) return false;
    *valor = p->itens[p->quantidade - 1];
    return true;
}

bool pilha_retirar(Pilha *p, int *valor) {
    if (!pilha_consultar(p, valor)) return false;
    --p->quantidade;
    return true;
}

void pilha_mostrar(const Pilha *p, FILE *destino) {
    fputc('[', destino);
    for (int i = 0; i < p->quantidade; i++) {
        if (i) fputc(' ', destino);
        fprintf(destino, "%d", p->itens[i]);
    }
    fputc(']', destino);
}
