#ifndef UTILS_H
#define UTILS_H

#include "deportista.h"

/*
    Aquí irán funciones útiles para el funcionamiento del programa.
*/

void mostrar_deportista(const Deportista *d);

void mostrar_deportistas(const Deportista *arreglo, int n);

void mostrar_top_n(Deportista *arreglo, int n, int top_n);

void copiar_arreglo(Deportista *destino, const Deportista *origen, int n);

int esta_ordenado_por_id(Deportista *arreglo, int n);

#endif