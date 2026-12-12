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
