#include "sort.h"

// 1. Método de la Burbuja (Bubble Sort)
void bubble_sort(Deportista *arreglo, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            // Si el actual es mayor que el siguiente, se intercambian
            if (arreglo[j].id > arreglo[j + 1].id) {
                Deportista temp = arreglo[j];
                arreglo[j] = arreglo[j + 1];
                arreglo[j + 1] = temp;
            }
        }
    }
}

// 2. Método de Selección (Selection Sort)
void selection_sort(Deportista *arreglo, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            // Buscamos el elemento más pequeño en el resto del arreglo
            if (arreglo[j].id < arreglo[min_idx].id) {
                min_idx = j;
            }
        }
        // Intercambiamos el más pequeño encontrado con la posición actual
        Deportista temp = arreglo[min_idx];
        arreglo[min_idx] = arreglo[i];
        arreglo[i] = temp;
    }
}

// 3. Método de Inserción (Insertion Sort)
void insertion_sort(Deportista *arreglo, int n) {
    for (int i = 1; i < n; i++) {
        Deportista key = arreglo[i];
        int j = i - 1;
        
        // Movemos los elementos que son mayores que "key" una posición adelante
        while (j >= 0 && arreglo[j].id > key.id) {
            arreglo[j + 1] = arreglo[j];
            j = j - 1;
        }
        arreglo[j + 1] = key;
    }
}
// 4. cocktail shaker sort
void cocktail_shaker_sort(Deportista *arreglo, int n) {
    int inicio = 0;
    int fin = n - 1;
    int hubo_intercambio = 1;

    while (hubo_intercambio) {
        hubo_intercambio = 0;

        // recorrido de izquierda a derecha
        for (int i = inicio; i < fin; i++) {
            if (arreglo[i].id > arreglo[i + 1].id) {
                Deportista temp = arreglo[i];
                arreglo[i] = arreglo[i + 1];
                arreglo[i + 1] = temp;
                hubo_intercambio = 1;
            }
        }

        // si no hubo intercambio, ya esta ordenado
        if (!hubo_intercambio) {
            break;
        }

        fin--;

        hubo_intercambio = 0;

        // recorrido de derecha a izquierda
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
