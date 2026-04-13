#ifndef SEARCH_H
#define SEARCH_H

#include "deportista.h"

int busqueda_secuencial_por_id(Deportista *arreglo, int n, int id_buscado);
int busqueda_binaria_iterativa_por_id(Deportista *arreglo, int n, int id_buscado);

#endif
