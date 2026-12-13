#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include "grafo.h"

struct grafo {
    int numero_vertices;
    int** matriz;
};

Grafo *grafo_criar(int n_vertices) {
    //Crio struct grafo
    Grafo *g = (Grafo*) malloc(sizeof(Grafo));

    //Coloco valores do n_vertice no struct
    g->numero_vertices = n_vertices;

    //Aloco vetor de linhas
    g->matriz = (int **) malloc(n_vertices * sizeof(int *));

    //Laco for pra criar a matriz
    for(int i = 0; i < n_vertices; i++){
            g->matriz[i] = (int*) malloc(n_vertices * sizeof(int)); 
        for(int j = 0; j< n_vertices; j++){
            g->matriz[i][j] = -1;
        }
    }

    //Retorno o grafo
    return g;
}

int grafo_colocar_aresta(Grafo *g, int u, int v, int peso){

    //Checagem para ver se o grafo existe
    if(g == NULL){
        return 0;
    }

    //Checagem para ver se bate com o número de vértices
    if(u > (g->numero_vertices - 1) || v > (g->numero_vertices - 1)){
        return 0;
    }

    //Checagem pra ver se os índices são negativos
    if(u < 0 || v < 0){
        return 0;
    }

    //Checagem para ver se o peso é negativo (O algoritmo de Dijkstra não permite isso)
    if(peso < 0){
        return 0;
    }

    //Escrita do peso da Aresta
    g->matriz[u][v] = peso;

    return 1;

}

int grafo_liberar(Grafo *g){
    
    //Checo para ver se o grafo já está nulo
    if(g == NULL){
        return 0;
    }

    //Cada malloc dado na matriz vai ser retirado com o free
    for(int i = 0; i < g->numero_vertices; i++){
        free(g->matriz[i]);
    }

    //Libero a matriz e por fim o data struct
    free(g->matriz);
    free(g);

    return 1;

}

int dijkstra(Grafo *g, int origem, int *dist, int *anterior){

    //Checagem pra ver se é nulo
    if(g == NULL){
        return 0;
    }

    //Criando variável tamanho
    int n_v = g->numero_vertices;

    //Testando pra ver se vai dar um nó inexistente
    if(origem < 0 || origem >= n_v){
        return 0;
    }

    //Criando vetor que só vai ser usado aqui
    int *fechado = (int*) malloc(n_v * sizeof(int));

    //Valores iniciais
    for(int i = 0; i < n_v; i++){
        fechado[i] = 0;
        dist[i] = INT_MAX;
        anterior[i] = -1;
    }

    dist[origem] = 0; //Valor inicial da origem deve ser zero;

    //Variavel que vai ditar o escolhido da vez 
    int escolhido;

    for(int k = 0; k < n_v; k++){

        escolhido = -1;

        for(int i = 0; i < n_v; i++){
            //Verifica se já foi fechado a distância
            if(fechado[i]){
                continue;
            }

            //Checa primeiro se ele é -1 para não dar error com valor inexistente e para colocar o escolhido
            //Depois é checado para ver o menor valor possível, nós inalcançáveis estarão com INT_MAX
            if(escolhido == -1 || dist[i] < dist[escolhido]){
                escolhido = i;
            }
        }

        if(escolhido == -1 || dist[escolhido] == INT_MAX){
            break;
        }

        fechado[escolhido] = 1;

        for(int j = 0; j < n_v; j++){

            //Checando se o vértice escolhido possui ligação com o da iteração
            if(g->matriz[escolhido][j] == -1){
                continue;
            }

            //Checando se o vértice da iteração está fechado
            if(fechado[j]){
                continue;
            }

            //Vê se o caminho novo é menor que o atual
            if(dist[escolhido] + g->matriz[escolhido][j] < dist[j]){
                dist[j] = dist[escolhido] + g->matriz[escolhido][j];
                anterior[j] = escolhido;
            }

        }
    }

    free(fechado);
    return 1;

}

void imprimir_caminho(int *anterior,int *distancia, int destino){

    if(distancia[destino] == INT_MAX){
        printf("Sem caminho");
        return;
    }    
    
    //Se tiver anterior impre o 1 caminho atee ele
    if(anterior[destino] != -1){
        imprimir_caminho(anterior, distancia, anterior[destino]);

        //Peso da última aresta = diferença entre as distâncias
        int peso = distancia[destino] - distancia[anterior[destino]];

        printf(" --[%d]--> ", peso);
    }

    //imprime o proprio vertice depois q acaba
    printf("%c", 'A' + destino);

}
