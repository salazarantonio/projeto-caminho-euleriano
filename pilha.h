#ifndef PILHA_H
#define PILHA_H
#include <stdbool.h>
#include <stdio.h>

typedef struct Pilha Pilha;

Pilha *pilha_nova(int limite);
void pilha_destruir(Pilha *p);
bool pilha_inserir(Pilha *p, int valor);
bool pilha_consultar(const Pilha *p, int *valor);
bool pilha_retirar(Pilha *p, int *valor);
void pilha_mostrar(const Pilha *p, FILE *destino);

#endif
