#include <stdlib.h>
#include "../include/Coloracao.h"

int grafo_e_2_colorivel(const GrafoLista *grafo)
{
    if (grafo == NULL || grafo->num_vertices < 0 ||
        (grafo->num_vertices > 0 && grafo->lista == NULL))
        return 0;

    int n = grafo->num_vertices;
    int *cor = calloc((size_t)n, sizeof(int));
    int *fila = malloc((size_t)n * sizeof(int));

    if (n > 0 && (cor == NULL || fila == NULL)) {
        free(cor);
        free(fila);
        return 0;
    }

    /* Cada componente recebe uma busca em largura independente. */
    for (int inicio = 0; inicio < n; inicio++) {
        if (cor[inicio] != 0)
            continue;

        int ini = 0, fim = 0;
        cor[inicio] = 1;
        fila[fim++] = inicio;

        while (ini < fim) {
            int u = fila[ini++];

            for (No *a = grafo->lista[u]; a != NULL; a = a->prox) {
                int v = a->vertice;

                if (v < 0 || v >= n) {
                    free(cor);
                    free(fila);
                    return 0;
                }

                /* Uma aresta ligando um vertice a ele mesmo impede
                   uma coloracao propria com duas cores. */
                if (u == v) {
                    free(cor);
                    free(fila);
                    return 0;
                }

                if (cor[v] == 0) {
                    cor[v] = 3 - cor[u]; /* alterna entre 1 e 2 */
                    fila[fim++] = v;
                } else if (cor[v] == cor[u]) {
                    free(cor);
                    free(fila);
                    return 0;
                }
            }
        }
    }

    free(cor);
    free(fila);
    return 1;
}

int menor_cor_disponivel(const GrafoLista *grafo, int v,
                         const int *cores, int num_cores)
{
    if (grafo == NULL || cores == NULL || grafo->lista == NULL ||
        v < 1 || v > grafo->num_vertices || num_cores < 0)
        return -1;

    /*
     * Basta testar as cores de 1 ate num_cores + 1:
     * entre num_cores + 1 cores, ao menos uma nao pode aparecer
     * entre os no maximo num_cores valores ja utilizados.
     */
    size_t limite = (size_t)num_cores + 2;
    unsigned char *usada = calloc(limite, sizeof(unsigned char));
    if (usada == NULL)
        return -1;

    int indice = v - 1;

    /* Marca as cores dos vizinhos que ja foram coloridos. */
    for (No *a = grafo->lista[indice]; a != NULL; a = a->prox) {
        int vizinho = a->vertice;

        if (vizinho < 0 || vizinho >= grafo->num_vertices) {
            free(usada);
            return -1;
        }

        int cor_vizinho = cores[vizinho];
        if (cor_vizinho > 0 && cor_vizinho <= num_cores)
            usada[cor_vizinho] = 1;
    }

    /* A primeira cor positiva nao marcada e a menor disponivel. */
    int cor = 1;
    while (cor <= num_cores + 1 && usada[cor])
        cor++;

    free(usada);
    return cor;
}
