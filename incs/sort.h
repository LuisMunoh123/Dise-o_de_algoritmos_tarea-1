#ifndef SORT_H
#define SORT_H

#include "deportista.h"

typedef enum {
    CAMPO_ID = 1,
    CAMPO_NOMBRE,
    CAMPO_EQUIPO,
    CAMPO_PUNTAJE,
    CAMPO_COMPETENCIAS
} CampoOrden;

void bubble_sort(Deportista *arreglo, int n, CampoOrden campo);
void selection_sort(Deportista *arreglo, int n, CampoOrden campo);
void insertion_sort(Deportista *arreglo, int n, CampoOrden campo);
void cocktail_shaker_sort(Deportista *arreglo, int n, CampoOrden campo);
void bubble_sort_por_puntaje_desc(Deportista *arreglo, int n);

#endif
