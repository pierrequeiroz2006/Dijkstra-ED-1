#ifndef GRAFO_H
#define GRAFO_H

typedef struct grafo Grafo;   

Grafo *grafo_criar(int n_vertices);
void   grafo_colocar_aresta(Grafo *g, int u, int v, int peso);
void   dijkstra(Grafo *g, int origem, int *dist, int *anterior);
void   imprimir_caminho(int *anterior, int destino);
void   grafo_liberar(Grafo *g);

#endif
