#ifndef GRAFO_H
#define GRAFO_H

typedef struct grafo Grafo;   

Grafo *grafo_criar(int n_vertices);
int grafo_colocar_aresta(Grafo *g, int u, int v, int peso);
int dijkstra(Grafo *g, int origem, int *dist, int *anterior);
void imprimir_caminho(int *anterior, int *distancia, int destino);
int grafo_liberar(Grafo *g);

#endif
