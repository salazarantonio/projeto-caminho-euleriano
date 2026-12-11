#include "grafo.h"
#include "pilha.h"
#include <limits.h>
#include <stdlib.h>

typedef struct Elo {
    int destino, id;
    struct Elo *proximo;
} Elo;

typedef struct {
    Elo *primeiro, *ultimo;
    int grau;
} Esquina;

struct Grafo {
    int vertices, arestas, capacidade;
    Esquina *lista;
    Elo *elos;
};

Grafo *grafo_novo(int vertices, int capacidade) {
    if (vertices < 1 || capacidade < 0 || capacidade > (INT_MAX - 2) / 2)
        return NULL;
    Grafo *g = malloc(sizeof *g);
    if (!g) return NULL;
    g->vertices = vertices;
    g->arestas = 0;
    g->capacidade = capacidade;
    g->lista = calloc((size_t)vertices, sizeof(Esquina));
    /* A entrada informa E. Reservamos os dois elos de cada rua de uma vez. */
    g->elos = capacidade ? calloc(2u * (size_t)capacidade, sizeof(Elo)) : NULL;
    if (!g->lista || (capacidade && !g->elos)) {
        grafo_destruir(g);
        return NULL;
    }
    return g;
}

void grafo_destruir(Grafo *g) {
    if (!g) return;
    free(g->lista);
    free(g->elos);
    free(g);
}

static void anexar(Esquina *lista, Elo *novo, int destino, int id) {
    *novo = (Elo){destino, id, NULL};
    if (lista->grau == 0) lista->primeiro = novo;
    else lista->ultimo->proximo = novo;
    lista->ultimo = novo;
    lista->grau++;
}

bool grafo_ligar(Grafo *g, int u, int v) {
    if (u < 0 || u >= g->vertices || v < 0 || v >= g->vertices ||
        g->arestas == g->capacidade) return false;

    int id = g->arestas++;
    anexar(&g->lista[u], &g->elos[2 * id], v, id);
    anexar(&g->lista[v], &g->elos[2 * id + 1], u, id);
    return true;
}

int grafo_grau(const Grafo *g, int v) {
    return v >= 0 && v < g->vertices ? g->lista[v].grau : -1;
}

static bool verificar_conexao(const Grafo *g, Analise *a) {
    bool *visto = calloc((size_t)g->vertices, sizeof(bool));
    Pilha *busca = pilha_nova(g->vertices);
    if (!visto || !busca) {
        free(visto);
        pilha_destruir(busca);
        return false;
    }

    int u;
    visto[a->inicio] = true;
    pilha_inserir(busca, a->inicio);
    while (pilha_retirar(busca, &u)) {
        for (const Elo *p = g->lista[u].primeiro; p; p = p->proximo) {
            int v = p->destino;
            if (!visto[v]) {
                visto[v] = true;
                pilha_inserir(busca, v);
            }
        }
    }
    for (int i = 0; i < g->vertices; ++i) {
        if (g->lista[i].grau && !visto[i]) {
            a->fora = i;
            break;
        }
    }
    pilha_destruir(busca);
    free(visto);
    return true;
}

bool grafo_analisar(const Grafo *g, Analise *a) {
    *a = (Analise){SEM_RUAS, -1, 0, -1};
    if (!g->arestas) return true;

    for (int v = 0; v < g->vertices; ++v) {
        int grau = g->lista[v].grau;
        if (grau && a->inicio < 0) a->inicio = v;
        if (grau % 2 == 1) {
            if (a->impares == 0) a->inicio = v;
            a->impares++;
        }
    }

    if (!verificar_conexao(g, a)) return false;
    if (a->fora != -1 || a->impares > 2) a->tipo = IMPOSSIVEL;
    else a->tipo = a->impares == 0 ? CIRCUITO : ABERTO;
    return true;
}

static void registrar(FILE *f, int passo, const Pilha *p, int rua, int v, int pos) {
    if (!f) return;
    fprintf(f, "%2d  ", passo);
    if (passo == 0) fprintf(f, "inicio em %d       ", v);
    else if (rua >= 0) fprintf(f, "a%d ate %d          ", rua, v);
    else fprintf(f, "rota[%d] = %d       ", pos, v);
    pilha_mostrar(p, f);
    fputc('\n', f);
}

int *grafo_percurso(const Grafo *g, const Analise *a, FILE *passos) {
    if (a->tipo != ABERTO && a->tipo != CIRCUITO) return NULL;
    int total = g->arestas + 1;
    int *rota = calloc((size_t)total, sizeof(int));
    bool *usada = calloc((size_t)g->arestas, sizeof(bool));
    const Elo **cursor = calloc((size_t)g->vertices, sizeof *cursor);
    Pilha *trilha = pilha_nova(total);
    int pos = total, passo = 0, u;
    if (!rota || !usada || !cursor || !trilha) goto liberar;

    for (int i = 0; i < g->vertices; ++i)
        cursor[i] = g->lista[i].primeiro;
    pilha_inserir(trilha, a->inicio);
    registrar(passos, passo, trilha, -1, a->inicio, -1);

    while (pilha_consultar(trilha, &u)) {
        const Elo *p = cursor[u];
        while (p && usada[p->id]) p = p->proximo;
        cursor[u] = p ? p->proximo : NULL;

        if (p) {
            usada[p->id] = true;
            pilha_inserir(trilha, p->destino);
            registrar(passos, ++passo, trilha, p->id, p->destino, -1);
        } else {
            pilha_retirar(trilha, &u);
            rota[--pos] = u;
            registrar(passos, ++passo, trilha, -1, u, pos);
        }
    }

liberar:
    pilha_destruir(trilha);
    free(cursor);
    free(usada);
    if (pos != 0) {
        free(rota);
        return NULL;
    }
    return rota;
}
