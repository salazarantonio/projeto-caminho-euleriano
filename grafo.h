#ifndef GRAFO_H
#define GRAFO_H
#include <stdbool.h>
#include <stdio.h>

typedef struct Grafo Grafo;
typedef enum { SEM_RUAS, IMPOSSIVEL, ABERTO, CIRCUITO } TipoRota;

typedef struct {
    TipoRota tipo;
    int inicio;
    int impares;
    int fora; /* -1 se a busca alcançou todos os vértices com ruas. */
} Analise;

Grafo *grafo_novo(int vertices, int capacidade);
void grafo_destruir(Grafo *g);
bool grafo_ligar(Grafo *g, int u, int v);
int grafo_grau(const Grafo *g, int v);

/* false indica falha no diagnóstico. IMPOSSIVEL é um diagnóstico válido. */
bool grafo_analisar(const Grafo *g, Analise *a);

/* Use a análise do mesmo grafo, sem modificá-lo entre as duas chamadas.
   O chamador libera o vetor de E + 1 posições com free.
   Passe NULL em passos para desativar a impressão da pilha. */
int *grafo_percurso(const Grafo *g, const Analise *a, FILE *passos);

#endif
