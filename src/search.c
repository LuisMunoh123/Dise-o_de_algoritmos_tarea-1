#include "search.h"

// Recorre todo el arreglo hasta encontrar el ID
int sequential_search_by_id(Deportista *arreglo, int n, int id_buscado) {
    for (int i = 0; i < n; i++) {
        if (arreglo[i].id == id_buscado) {
            return i; // retorna la posición donde lo encontró
        }
    }
    return -1;
}

// Requiere que el arreglo esté ordenado por ID ascendente
int binary_search_by_id(Deportista *arreglo, int n, int id_buscado) {
    int izquierda = 0;
    int derecha = n - 1;

    while (izquierda <= derecha) {
        int medio = izquierda + (derecha - izquierda) / 2;

        if (arreglo[medio].id == id_buscado) {
            return medio;
        }

        if (arreglo[medio].id < id_buscado) {
            izquierda = medio + 1;
        } else {
            derecha = medio - 1;
        }
    }

    return -1;
}