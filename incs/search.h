#ifndef SEARCH_H
#define SEARCH_H

#include "deportista.h"

/*
    Para la búsqueda de datos
*/

// Búsqueda secuencial por ID
int sequential_search_by_id(Deportista *arreglo, int n, int id_buscado);

// Búsqueda binaria iterativa por ID
int binary_search_by_id(Deportista *arreglo, int n, int id_buscado);

#endif