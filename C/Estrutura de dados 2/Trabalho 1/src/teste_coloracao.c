#include <stdio.h>
#include "../include/Lista.h"
#include "../include/Coloracao.h"

static void testar_2_coloracao(const char *arquivo, const char *nome, int esperado)
{
    GrafoLista *g = ler_grafo_lista(arquivo);
    if (g == NULL) {
        printf("FALHA ao carregar %s\n", arquivo);
        return;
    }
    int obtido = grafo_e_2_colorivel(g);
    printf("%-28s esperado: %s | obtido: %s | %s\n",
           nome, esperado ? "SIM" : "NAO", obtido ? "SIM" : "NAO",
           obtido == esperado ? "PASSOU" : "FALHOU");
    liberar_grafo_lista(g);
}

int main(void)
{
    printf("=== QUESTAO 1: GRAFO 2-COLORIVEL ===\n");
    testar_2_coloracao("../dados/coloracao/bipartido.txt", "Bipartido", 1);
    testar_2_coloracao("../dados/coloracao/nao_bipartido.txt", "Contem ciclo impar", 0);
    testar_2_coloracao("../dados/coloracao/desconexo_bipartido.txt", "Desconexo + isolados", 1);
    testar_2_coloracao("../dados/coloracao/laco.txt", "Com laco", 0);

    printf("\n=== QUESTAO 2: MENOR COR DISPONIVEL ===\n");
    GrafoLista *g = ler_grafo_lista("../dados/coloracao/q2_menor_cor.txt");
    if (g == NULL) {
        printf("FALHA ao carregar grafo da Questao 2\n");
        return 1;
    }

    /* Vetor indexado por vertice - 1; zero significa sem cor. */
    int cores[6] = {0, 1, 2, 4, 0, 0};
    int obtida = menor_cor_disponivel(g, 1, cores, 4);
    printf("Vertice 1, vizinhos com cores 1, 2 e 4: esperado 3 | obtido %d | %s\n",
           obtida, obtida == 3 ? "PASSOU" : "FALHOU");

    int cores2[6] = {0, 1, 2, 3, 0, 0};
    obtida = menor_cor_disponivel(g, 1, cores2, 4);
    printf("Vertice 1, vizinhos com cores 1, 2 e 3: esperado 4 | obtido %d | %s\n",
           obtida, obtida == 4 ? "PASSOU" : "FALHOU");

    liberar_grafo_lista(g);
    return 0;
}
