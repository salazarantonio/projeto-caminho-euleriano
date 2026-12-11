# Rota de coleta com o algoritmo de Hierholzer

Universidade Federal da Paraíba, Estrutura de Dados I, 2026.2  
Professor Daniel Faustino Lacerda de Souza  
Estudante Antônio Salazar  
Matrícula **[preencher]**  
Algoritmo 10, Caminho Euleriano  
Vídeo **[inserir link de acesso]**

## O problema

O caminhão precisa atravessar cada rua de mão dupla uma única vez. Uma esquina pode aparecer várias vezes. Para um grafo com ruas, a busca verifica se todas as esquinas de grau positivo estão conectadas. Com essa condição satisfeita, há três possibilidades.

| Vértices de grau ímpar | Resultado |
| --- | --- |
| 0 | Circuito, com partida e chegada no mesmo vértice |
| 2 | Caminho aberto, de um ímpar até o outro |
| Mais de 2 | Impossível cobrir todas as arestas uma única vez em um só percurso |

A entrada sem ruas tem tratamento próprio. O programa informa que não há arestas a percorrer. Um grafo desconexo com ruas em componentes distintas também recebe um diagnóstico. O objetivo é cobrir as ruas. O programa não compara distâncias nem otimiza trajetos com ruas repetidas.

## Compilação e execução

Use o GCC a partir da pasta que contém `main.c`. O projeto usa apenas a biblioteca padrão de C99.

### Windows com PowerShell

```powershell
gcc -std=c99 -Wall -Wextra -pedantic -o euler.exe main.c grafo.c pilha.c
.\euler.exe exemplos\bairro.txt
.\euler.exe -p exemplos\bairro.txt
.\euler.exe exemplos\desconexo.txt
```

### Linux ou macOS com GCC

```sh
gcc -std=c99 -Wall -Wextra -pedantic -o euler main.c grafo.c pilha.c
./euler exemplos/bairro.txt
./euler -p exemplos/bairro.txt
./euler exemplos/desconexo.txt
```

O programa aceita `euler [-p] [arquivo]`. Use `-p` antes do nome do arquivo para exibir cada operação e o estado da pilha da base ao topo. Sem arquivo, ele lê a entrada padrão até o fim. Para digitar manualmente, finalize com Ctrl+Z e Enter no Windows ou Ctrl+D no Linux.

O código de saída 0 indica percurso encontrado ou ausência de ruas. O código 2 indica um grafo válido sem percurso euleriano. O código 1 indica erro de entrada, arquivo ou memória.

## Formato da entrada

A primeira linha traz dois inteiros decimais, `V E`. O primeiro é o número de vértices, a partir de 1, e o segundo é o número de arestas, a partir de 0. Em seguida vêm exatamente E pares `u v`. Os índices vão de 0 a V − 1. Use apenas números naturais separados por espaços ou quebras de linha. Não inclua comentários, rótulos de ruas ou dados adicionais.

Os números precisam caber no tipo `int`. O programa limita E a `(INT_MAX - 2) / 2` para representar os dois elos de cada rua e o contador de passos. O tamanho real também depende da memória disponível. Laços e arestas paralelas são aceitos.

### Bairro do vídeo

![Quadra e triângulo unidos na esquina 2](bairro.svg)

O arquivo [exemplos/bairro.txt](exemplos/bairro.txt) contém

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

As arestas recebem os identificadores a0 a a6 nessa ordem. A quadra liga 0, 1, 2, 3 e 0. As três últimas ruas formam um triângulo que compartilha a esquina 2 com a quadra.

Saída esperada sem `-p`

```text
Vertices: 6   Arestas: 7
Graus: 0=2 1=2 2=4 3=2 4=2 5=2
Vertices de grau impar: 0
Circuito euleriano:
0 -> 1 -> 2 -> 4 -> 5 -> 2 -> 3 -> 0
```

A pilha chega a `[0 1 2 3 0]` no passo 4. Nos passos 5 e 6, o algoritmo escreve 0 e 3 nas posições 7 e 6 de `rota`. Quando o vértice 2 volta ao topo, o algoritmo pode explorar o triângulo e incorporá-lo. Os índices do vetor vão de 0 a 7. O resultado final depende da ordem das listas, que preservam a ordem da entrada.

### Caso sem solução

No arquivo [exemplos/desconexo.txt](exemplos/desconexo.txt), os dois triângulos têm todos os graus pares. Falta uma ligação entre eles. O vértice 6, sem ruas, não interfere no diagnóstico.

```text
Vertices: 7   Arestas: 6
Graus: 0=2 1=2 2=2 3=2 4=2 5=2 6=0
Vertices de grau impar: 0
Nao existe percurso euleriano.
Grafo desconexo. De 0 nao se alcanca 3, que tem ruas.
```

## Implementação e custo

| Arquivo | Responsabilidade |
| --- | --- |
| [grafo.h](grafo.h) | Interface do TAD Grafo e resultado da análise |
| [grafo.c](grafo.c) | Listas encadeadas, conectividade, paridade e Hierholzer |
| [pilha.h](pilha.h) e [pilha.c](pilha.c) | Interface e implementação da pilha de inteiros em vetor |
| [main.c](main.c) | Leitura, validação, diagnóstico e apresentação da rota |

Cada rua ocupa dois elos de lista com o mesmo identificador. A marcação em `usada` vale para os dois sentidos. O cursor de cada lista avança sem reiniciar. A busca de conectividade marca vértices, enquanto Hierholzer marca arestas. Para um circuito, a análise escolhe o primeiro vértice com ruas. Para um caminho aberto, escolhe o primeiro ímpar.

Criar as listas e inserir E ruas leva O(V + E). Os graus exigem O(V) e a busca em profundidade, O(V + E). Em Hierholzer, os cursores percorrem no máximo 2E elos. Há E + 1 inserções na pilha e E + 1 retiradas, todas de custo constante. O tempo e o espaço totais são O(V + E) no modo normal, considerando inteiros de tamanho fixo. A opção `-p` pode acrescentar O(E²) operações de impressão.

## Verificação opcional

O verificador compara o diagnóstico com uma busca exaustiva independente nos 8.008 multigrafos de quatro vértices com zero a seis arestas, incluindo laços e ruas paralelas. Para cada percurso encontrado, verifica que ele usa cada aresta uma única vez. Essa busca exaustiva pertence somente aos testes.

```sh
gcc -std=c99 -Wall -Wextra -pedantic -o testar testes/verificar.c grafo.c pilha.c
./testar
```

No Windows, compile com `-o testar.exe` e execute `.\testar.exe`.

| Arquivo em exemplos | Resultado esperado |
| --- | --- |
| bairro.txt | Circuito de sete ruas a partir de 0 |
| aberto.txt | Caminho aberto de 1 até 3 |
| desconexo.txt | O componente de 0 não alcança 3 |
| impares.txt | Quatro vértices de grau ímpar |
| isolado.txt | Mesmo circuito do bairro, com o vértice 6 isolado |
| paralelas.txt | Um laço em 0 e duas arestas distintas entre 0 e 1 |
| vazio.txt | Nenhuma rua a percorrer |

## Referências

- André Backes. *Estrutura de Dados Descomplicada em Linguagem C*, seção 10.4.10, “Grafo euleriano”. Leitura indicada no enunciado.
- CP-Algorithms. [Finding the Eulerian path in O(M)](https://cp-algorithms.com/graph/euler_path.html). Ideia iterativa com pilha. Esta implementação escolhe um vértice ímpar diretamente quando o percurso é aberto.
