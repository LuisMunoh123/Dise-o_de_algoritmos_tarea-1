#include "sort.h"

// 1. bubble sort optimizado por id
void bubble_sort(Deportista *arreglo, int n) {
    int hubo_intercambio;

    for (int i = 0; i < n - 1; i++) {
        hubo_intercambio = 0;

        for (int j = 0; j < n - i - 1; j++) {
            if (arreglo[j].id > arreglo[j + 1].id) {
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

// 2. selection sort optimizado por id
void selection_sort(Deportista *arreglo, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;

        for (int j = i + 1; j < n; j++) {
            if (arreglo[j].id < arreglo[min_idx].id) {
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

// 3. insertion sort estandar por id
void insertion_sort(Deportista *arreglo, int n) {
    for (int i = 1; i < n; i++) {
        Deportista key = arreglo[i];
        int j = i - 1;

        while (j >= 0 && arreglo[j].id > key.id) {
            arreglo[j + 1] = arreglo[j];
            j--;
        }

        arreglo[j + 1] = key;
    }
}

// 4. cocktail shaker sort por id
void cocktail_shaker_sort(Deportista *arreglo, int n) {
    int inicio = 0;
    int fin = n - 1;
    int hubo_intercambio = 1;

    while (hubo_intercambio) {
        hubo_intercambio = 0;

        for (int i = inicio; i < fin; i++) {
            if (arreglo[i].id > arreglo[i + 1].id) {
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
            if (arreglo[i - 1].id > arreglo[i].id) {
                Deportista temp = arreglo[i - 1];
                arreglo[i - 1] = arreglo[i];
                arreglo[i] = temp;
                hubo_intercambio = 1;
            }
        }

        inicio++;
    }
}

// 5. bubble sort por puntaje de mayor a menor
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
