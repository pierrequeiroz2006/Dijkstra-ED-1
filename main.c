// gcc -Wall -Wextra -o teste main.c
// ./teste

#include "grafo.c"

int main(void) {
    int n = 4;

    //Criamos um grafo com 4 vértices, nesse momento suas arestas não possuem peso
    Grafo *g = grafo_criar(n);

    //Colocamos as arestas e peso nelas, assim como no exemplo do papel feito no vídeo;

    //Primeiro, aas ligaçoes de A
    grafo_colocar_aresta(g,0,1,4); // A --4--> B
    grafo_colocar_aresta(g,0,2,1); // A --1--> C 

    //Dai cadastra agora as ligacoes de B
    grafo_colocar_aresta(g,1,3,1); // B --1--> D

    //Cadastro as ligações de C
    grafo_colocar_aresta(g,2,1,2); // C --2--> B
    grafo_colocar_aresta(g,2,3,5); // C --5--> D


    //Printamos a situação atual da matriz
    printf("Numero de vertices = %d\n\n", g->numero_vertices);

    for (int i = 0; i < n; i++) {
        
        for (int j = 0; j < n; j++)

            printf("%3d", g->matriz[i][j]);

        printf("\n");

    }

    //Os vetores que vamos utilizar
    int *dist = malloc(n * sizeof(int));
    int *anterior = malloc(n * sizeof(int));

    //Rodamos o Dijkstra a partir de A (vértice 0); ele preenche dist e anterior
    dijkstra(g, 0, dist, anterior);

    //Mostramos os vetores
    printf("\ndist: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", dist[i]);
    }

    printf("\nanterior: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", anterior[i]);
    }
    printf("\n");

    //Mostramno o caminho até cada vértice
    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("%c: ", 'A' + i);
        imprimir_caminho(anterior, dist, i);
        printf("\n");
    }

    //Liberamos tudo que foi alocado
    free(dist);
    free(anterior);
    grafo_liberar(g);

    return 0;
}


