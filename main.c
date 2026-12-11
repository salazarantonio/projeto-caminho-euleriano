#include "grafo.h"
#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Lê um natural decimal sem permitir estouro de int. */
static bool natural(FILE *arq, int *saida) {
    int c;
    do c = fgetc(arq); while (isspace(c));
    if (!isdigit(c)) return false;
    int valor = 0;
    do {
        int digito = c - '0';
        if (valor > (INT_MAX - digito) / 10) return false;
        valor = 10 * valor + digito;
        c = fgetc(arq);
    } while (isdigit(c));
    if (c != EOF && !isspace(c)) return false;
    *saida = valor;
    return true;
}

static Grafo *ler_grafo(FILE *arq, int *v, int *e) {
    if (!natural(arq, v) || !natural(arq, e) || *v == 0 || *e > (INT_MAX-2)/2) {
        fputs("Entrada invalida. Informe V positivo e E nao negativo dentro dos limites.\n", stderr);
        return NULL;
    }
    Grafo *g = grafo_novo(*v, *e);
    if (!g) {
        fputs("Sem memoria para criar o grafo.\n", stderr);
        return NULL;
    }
    for (int id = 0; id < *e; id++) {
        int x, y;
        if (!natural(arq, &x) || !natural(arq, &y) || !grafo_ligar(g, x, y)) {
            fprintf(stderr, "Aresta a%d invalida. Use dois vertices entre 0 e %d.\n", id, *v - 1);
            grafo_destruir(g);
            return NULL;
        }
    }
    int c;
    do c = fgetc(arq); while (isspace(c));
    if (c != EOF || ferror(arq)) {
        fputs("Falha na leitura ou dados apos a ultima aresta.\n", stderr);
        grafo_destruir(g);
        return NULL;
    }
    return g;
}

static int resolver(const Grafo *g, int v, int e, bool detalhar) {
    Analise a;
    if (!grafo_analisar(g, &a)) {
        fputs("Sem memoria para analisar a conexao.\n", stderr);
        return 1;
    }
    printf("Vertices: %d   Arestas: %d\n", v, e);
    if (a.tipo == SEM_RUAS) {
        puts("Sem arestas. Nao ha ruas a percorrer.");
        return 0;
    }
    printf("Graus:");
    for (int i = 0; i < v; ++i) printf(" %d=%d", i, grafo_grau(g, i));
    printf("\nVertices de grau impar: %d\n", a.impares);

    if (a.tipo == IMPOSSIVEL) {
        puts("Nao existe percurso euleriano.");
        if (a.fora != -1)
            printf("Grafo desconexo. De %d nao se alcanca %d, que tem ruas.\n", a.inicio, a.fora);
        if (a.impares > 2)
            printf("Ha %d vertices de grau impar. Sao permitidos 0 ou 2.\n", a.impares);
        return 2;
    }
    if (detalhar) puts("Passo e acao        Pilha (base ate o topo)");
    int *rota = grafo_percurso(g, &a, detalhar ? stdout : NULL);
    if (!rota) {
        fputs("Falha ao construir o percurso.\n", stderr);
        return 1;
    }
    puts(a.tipo == CIRCUITO ? "Circuito euleriano:" : "Caminho euleriano aberto:");
    printf("%d", rota[0]);
    for (int i = 1; i <= e; ++i) printf(" -> %d", rota[i]);
    putchar('\n');
    free(rota);
    return 0;
}

int main(int argc, char **argv) {
    bool detalhar = argc > 1 && strcmp(argv[1], "-p") == 0;
    int primeiro = detalhar ? 2 : 1;
    if (argc > primeiro + 1) {
        fprintf(stderr, "Uso: %s [-p] [arquivo]\n", argv[0]);
        return 1;
    }
    FILE *arq = argc == primeiro ? stdin : fopen(argv[primeiro], "r");
    if (!arq) {
        perror(argv[primeiro]);
        return 1;
    }
    int v, e;
    Grafo *g = ler_grafo(arq, &v, &e);
    if (arq != stdin) fclose(arq);
    if (!g) return 1;
    int status = resolver(g, v, e, detalhar);
    grafo_destruir(g);
    return status;
}
