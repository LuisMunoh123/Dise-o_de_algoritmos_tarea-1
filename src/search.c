#include "search.h"

int busqueda_secuencial_por_id(Deportista *arreglo, int n, int id_buscado) {
    for (int i = 0; i < n; i++) {
        if (arreglo[i].id == id_buscado) {
            return i;
        }
    }
    return -1;
}

int busqueda_binaria_iterativa_por_id(Deportista *arreglo, int n, int id_buscado) {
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
