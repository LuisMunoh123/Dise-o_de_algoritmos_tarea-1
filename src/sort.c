#include <string.h>
#include "sort.h"

int comparar_deportistas(const Deportista *a, const Deportista *b, CampoOrden campo) {
    switch (campo) {
        case CAMPO_ID:
            if (a->id < b->id) return -1;
            if (a->id > b->id) return 1;
            return 0;

        case CAMPO_NOMBRE:
            return strcmp(a->nombre, b->nombre);

        case CAMPO_EQUIPO:
            return strcmp(a->equipo, b->equipo);

        case CAMPO_PUNTAJE:
            if (a->puntaje < b->puntaje) return -1;
            if (a->puntaje > b->puntaje) return 1;
            return 0;

        case CAMPO_COMPETENCIAS:
            if (a->competencias < b->competencias) return -1;
            if (a->competencias > b->competencias) return 1;
            return 0;

        default:
            return 0;
    }
}

// 1. bubble sort optimizado
void bubble_sort(Deportista *arreglo, int n, CampoOrden campo) {
    int hubo_intercambio;

    for (int i = 0; i < n - 1; i++) {
        hubo_intercambio = 0;

        for (int j = 0; j < n - i - 1; j++) {
            if (comparar_deportistas(&arreglo[j], &arreglo[j + 1], campo) > 0) {
                Deportista temp = arreglo[j];
                arreglo[j] = arreglo[j + 1];
                arreglo[j + 1] = temp;
                hubo_intercambio = 1;
            }
        }

        if (!hubo_intercambio) {
            break;
        }
    }
}

// 2. selection sort optimizado
void selection_sort(Deportista *arreglo, int n, CampoOrden campo) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;

        for (int j = i + 1; j < n; j++) {
            if (comparar_deportistas(&arreglo[j], &arreglo[min_idx], campo) < 0) {
                min_idx = j;
            }
        }

        if (min_idx != i) {
            Deportista temp = arreglo[min_idx];
            arreglo[min_idx] = arreglo[i];
            arreglo[i] = temp;
        }
    }
}

// 3. insertion sort estandar
void insertion_sort(Deportista *arreglo, int n, CampoOrden campo) {
    for (int i = 1; i < n; i++) {
        Deportista key = arreglo[i];
        int j = i - 1;

        while (j >= 0 && comparar_deportistas(&arreglo[j], &key, campo) > 0) {
            arreglo[j + 1] = arreglo[j];
            j--;
        }

        arreglo[j + 1] = key;
    }
}

// 4. cocktail shaker sort
void cocktail_shaker_sort(Deportista *arreglo, int n, CampoOrden campo) {
    int inicio = 0;
    int fin = n - 1;
    int hubo_intercambio = 1;

    while (hubo_intercambio) {
        hubo_intercambio = 0;

        for (int i = inicio; i < fin; i++) {
            if (comparar_deportistas(&arreglo[i], &arreglo[i + 1], campo) > 0) {
                Deportista temp = arreglo[i];
                arreglo[i] = arreglo[i + 1];
                arreglo[i + 1] = temp;
                hubo_intercambio = 1;
            }
        }

        if (!hubo_intercambio) {
            break;
        }

        fin--;
        hubo_intercambio = 0;

        for (int i = fin; i > inicio; i--) {
            if (comparar_deportistas(&arreglo[i - 1], &arreglo[i], campo) > 0) {
                Deportista temp = arreglo[i - 1];
                arreglo[i - 1] = arreglo[i];
                arreglo[i] = temp;
                hubo_intercambio = 1;
            }
        }

        inicio++;
    }
}

// 5. bubble sort por puntaje descendente para ranking
void bubble_sort_por_puntaje_desc(Deportista *arreglo, int n) {
    int hubo_intercambio;

    for (int i = 0; i < n - 1; i++) {
        hubo_intercambio = 0;

        for (int j = 0; j < n - i - 1; j++) {
            if (arreglo[j].puntaje < arreglo[j + 1].puntaje) {
                Deportista temp = arreglo[j];
                arreglo[j] = arreglo[j + 1];
                arreglo[j + 1] = temp;
                hubo_intercambio = 1;
            }
        }

        if (!hubo_intercambio) {
            break;
        }
    }
}
