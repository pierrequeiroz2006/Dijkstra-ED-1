// gcc -Wall -Wextra -o teste main.c
// ./teste

#include "grafo.c"

int main(void) {
    int n = 10;
    Grafo *g = grafo_criar(n);

    printf("numero_vertices = %d\n", g->numero_vertices);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%3d", g->matriz[i][j]);
        printf("\n");
    }
    return 0;
}
