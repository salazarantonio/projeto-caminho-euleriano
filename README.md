# Caminho Euleriano em C

**Estrutura de Dados I (2026.2) — Projeto Final**

- **Nome** Antônio Salazar
- **Algoritmo** 10, Caminho Euleriano (Hierholzer)
- **Vídeo** [https://youtu.be/wBReTY44dF4](https://youtu.be/wBReTY44dF4)

Implementação em C do algoritmo de Hierholzer para construir caminhos e circuitos eulerianos em grafos não direcionados.

## Compilar

```sh
make
```

Compilação direta com GCC

```sh
gcc -std=c99 -Wall -Wextra -pedantic -O2 main.c grafo.c pilha.c -o euler
```

## Executar

```sh
make run
./euler exemplos/bairro.txt
./euler -p exemplos/bairro.txt
```

O alvo `run` executa o exemplo do bairro. A opção `-p` mostra cada passo da pilha. Sem arquivo, o programa lê da entrada padrão.

No Windows, use o GNU Make pelo MSYS2. Para compilar e rodar direto no PowerShell, troque `-o euler` por `-o euler.exe` e execute `.\euler.exe exemplos\bairro.txt`.

## Formato da entrada

A primeira linha tem `V E`, o número de vértices e de arestas. Em seguida, vêm `E` pares `u v`, um por aresta de mão dupla. Os vértices são numerados de `0` a `V - 1`.

## Exemplo

O arquivo do exemplo é [exemplos/bairro.txt](exemplos/bairro.txt).

```text
6 7
0 1
1 2
2 3
3 0
2 4
4 5
5 2
```

O programa mostra o circuito.

```text
Vertices: 6   Arestas: 7
Graus: 0=2 1=2 2=4 3=2 4=2 5=2
Vertices de grau impar: 0
Circuito euleriano:
0 -> 1 -> 2 -> 4 -> 5 -> 2 -> 3 -> 0
```

## Organização (TAD)

- `grafo.h` e `grafo.c` — interface do grafo, listas de adjacência, diagnóstico e Hierholzer.
- `pilha.h` e `pilha.c` — interface e implementação da pilha em vetor.
- `main.c` — leitura da entrada e exibição da rota.
- `testes/verificar.c` — verificador de multigrafos pequenos.

Use `make test` para rodar o verificador e `make clean` para remover os executáveis.

## Complexidade

`V` conta os vértices (esquinas) e `E` conta as arestas (ruas). No exemplo, `V = 6` e `E = 7`. O tempo e a memória são `O(V + E)`. Com `-p`, imprimir a pilha a cada passo pode acrescentar `O(E²)` operações de saída.

## Referências

- André Backes, *Estrutura de Dados Descomplicada em Linguagem C*, seção 10.4.10.
- CP-Algorithms, [Finding the Eulerian path in O(M)](https://cp-algorithms.com/graph/euler_path.html).
