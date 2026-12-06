#ifndef COLORACAO_H
#define COLORACAO_H

#include "Lista.h"


int grafo_e_2_colorivel(const GrafoLista *grafo);

int menor_cor_disponivel(const GrafoLista *grafo, int v,
                         const int *cores, int num_cores);

#endif
