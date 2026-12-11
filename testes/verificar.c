#include "../grafo.h"
#include "../pilha.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

/* Oráculo independente: experimenta todas as ruas disponíveis em cada passo.
   A busca exaustiva é exclusiva dos testes pequenos. */
enum { V = 4, MAX_RUAS = 6 };
static int x[MAX_RUAS], y[MAX_RUAS], casos;

static int outro(int id, int v) {
    if (x[id] == v) return y[id];
    if (y[id] == v) return x[id];
    return -1;
}

static bool existe(int v, int e, int faltam) {
    if (!faltam) return true;
    for (int i = 0; i < e; i++) {
        int w = outro(i, v);
        if (w >= 0 && (faltam & (1 << i)) && existe(w, e, faltam ^ (1 << i)))
            return true;
    }
    return false;
}

static void conferir(int e) {
    Grafo *g = grafo_novo(V, e);
    assert(g);
    for (int i = 0; i < e; ++i) assert(grafo_ligar(g, x[i], y[i]));
    Analise a;
    assert(grafo_analisar(g, &a));
    int todas = (1 << e) - 1;
    bool tem = false;
    for (int i = 0; i < V && !tem; i++) tem = existe(i, e, todas);
    assert(tem == (a.tipo != IMPOSSIVEL));
    if (!e) assert(a.tipo == SEM_RUAS);
    int *r = grafo_percurso(g, &a, NULL);
    if (!tem || !e) {
        assert(!r);
    } else {
        assert(r && r[0] == a.inicio);
        assert((r[0] == r[e]) == (a.tipo == CIRCUITO));
        int livres = todas;
        for (int j = 0; j < e; j++) {
            int id = 0;
            while (id < e && (!(livres & (1 << id)) || outro(id, r[j]) != r[j+1]))
                id++;
            assert(id < e);
            livres ^= 1 << id;
        }
        assert(livres == 0);
        free(r);
    }
    grafo_destruir(g);
    casos++;
}

static void enumerar(int e, int inicial) {
    conferir(e);
    if (e == MAX_RUAS) return;
    for (int k = inicial; k < V * V; k++) {
        if (k / V > k % V) continue;
        x[e] = k / V;
        y[e] = k % V;
        enumerar(e + 1, k);
    }
}

int main(void) {
    int v;
    Pilha *p = pilha_nova(2);
    assert(p && !pilha_retirar(p, &v));
    assert(pilha_inserir(p, 3) && pilha_inserir(p, 5));
    assert(!pilha_inserir(p, 9));
    assert(pilha_consultar(p, &v) && v == 5);
    assert(pilha_retirar(p, &v) && v == 5);
    assert(pilha_retirar(p, &v) && v == 3);
    pilha_destruir(p);
    enumerar(0, 0);
    printf("OK: %d multigrafos com 4 vertices e ate 6 arestas.\n", casos);
    return 0;
}
