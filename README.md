# Algoritmo de Dijkstra em C

> Projeto de Estrutura de Dados 1, valendo a terceira nota da disciplina.

## Sobre o projeto

O progama recebe um grafo e retorna o menor caminho possível para chegar em todos os vértices partindo de um vértice de origem.



## Estrutura dos arquivos

| Arquivo   | Conteúdo                                         |
|-----------|--------------------------------------------------|
| `grafo.h` | Contrato do progama                              |
| `grafo.c` | O código de cada função do contrato              |
| `main.c`  | Testando o código e aplicando as funções         |

## Funções do TAD

### `Grafo *grafo_criar(int n_vertices)`
Cria o grafo recebendo somente o número inteiro de vértices e devolve o endereço do grafo

### `int grafo_colocar_aresta(Grafo *g, int u, int v, int peso)`
Recebe o grafo, o int U é o vértice escolhido pra dizer a origem da aresta e o V diz para onde ela está apontando, o Peso diz o valor que aquela aresta vai possuir. Exemplo: temos 3 vértices, sendo o 0 o primeiro, 1 o segundo e o 2 o terceiro, se quero fazer o primeiro apontar pro segundo com aresta valendo 50 fazemos `grafo_colocar_aresta(grafo,0,1,50);`

### `int grafo_liberar(Grafo *g)`
Basicamente ele libera os mallocs feitos para o grafo, a fim de não vazar memória

### `int dijkstra(Grafo *g, int origem, int *dist, int *anterior)`

1 - A origem começa com distância 0 e todos os outros vértices com distância infinita.

2 -Entre os vértices que ainda não foram fechados, o algoritmo escolhe o de menor distância e o fecha. Daí, a distância dele é definitiva.

3 -Para cada vizinho aberto do vértice escolhido, ele testa se passar pelo escolhido gera um caminho mais curto. Se gerar, atualiza a distância do vizinho e registra o escolhido como vértice anterior. 

Os passos 2 e 3 se repetem até todos os vértices estarem fechados ou até os que sobraram serem inalcançáveis.

### `void imprimir_caminho(int *anterior, int *distancia, int destino)`
Imprime o caminho por meio de um código de recursão

## Como compilar e executar

```bash
gcc -Wall -Wextra -o teste main.c
./teste
```


## Formato da entrada

O grafo é montado no `main.c`. Para usar outro grafo:

1. Altere `int n = 4;` para o número de vértices. Eles são numerados de 0 a n-1.
2. Para cada aresta, chame `grafo_colocar_aresta(g, u, v, peso);`.
   O grafo é **direcionado**: a aresta vai de `u` para `v`.
   Para uma aresta de mão dupla, chame também `grafo_colocar_aresta(g, v, u, peso);`.
3. Na chamada `dijkstra(g, 0, dist, anterior);`, troque o `0` pelo vértice de origem.

Os pesos devem ser inteiros **não negativos**. Na matriz, `-1` indica que não existe aresta.
Vértices que não podem ser alcançados a partir da origem ficam com distância `INT_MAX`.

## Exemplo

O `main.c` monta um grafo direcionado com 4 vértices (A = 0, B = 1, C = 2, D = 3) e as seguintes arestas:

| Origem | Destino | Peso |
|--------|---------|------|
| A      | B       | 4    |
| A      | C       | 1    |
| B      | D       | 1    |
| C      | B       | 2    |
| C      | D       | 5    |

Em seguida, executa o Dijkstra a partir de A e imprime a matriz de adjacência, os vetores `dist` e `anterior` e o menor caminho até cada vértice.

Saída do programa:

```
Numero de vertices = 4

 -1  4  1 -1
 -1 -1 -1  1
 -1  2 -1  5
 -1 -1 -1 -1

dist: 0 3 1 4 
anterior: -1 2 0 1 

A: A
B: A --[1]--> C --[2]--> B
C: A --[1]--> C
D: A --[1]--> C --[2]--> B --[1]--> D
```

O caminho direto de A até B custa 4, mas o algoritmo encontra um caminho mais curto passando por C, que custa 1 + 2 = 3. O mesmo acontece com D: o caminho A → C → D custa 6, e A → C → B → D custa 4.

## Vídeo

[Vídeo de explicação](https://youtu.be/paLIa0QtyyA?si=wy806k2rrLifoaAS)

## Autor(es)

- Pierre Queiroz da Costa Pereira - Matrícula: 20250113805
