#include <stdio.h>
#include "utils.h"

void mostrar_deportista(const Deportista *d) {
    if (d == NULL) {
        return;
    }

    printf("ID: %d | Nombre: %s | Equipo: %s | Puntaje: %.2f | Competencias: %d\n",
           d->id, d->nombre, d->equipo, d->puntaje, d->competencias);
}

void mostrar_deportistas(const Deportista *arreglo, int n) {
    if (arreglo == NULL || n <= 0) {
        printf("No hay deportistas para mostrar.\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        mostrar_deportista(&arreglo[i]);
    }
}

void copiar_arreglo(Deportista *destino, const Deportista *origen, int n) {
    if (destino == NULL || origen == NULL || n <= 0) {
        return;
    }

    for (int i = 0; i < n; i++) {
        destino[i] = origen[i];
    }
}

int esta_ordenado_por_id(Deportista *arreglo, int n) {
    if (arreglo == NULL || n <= 1) {
        return 1;
    }

    for (int i = 0; i < n - 1; i++) {
        if (arreglo[i].id > arreglo[i + 1].id) {
            return 0;
        }
    }

    return 1;
}

void mostrar_top_n(Deportista *arreglo, int n, int top_n) {
    if (arreglo == NULL || n <= 0) {
        printf("No hay deportistas cargados.\n");
        return;
    }

    if (top_n > n) {
        top_n = n;
    }

    printf("\n===== TOP %d DEPORTISTAS =====\n", top_n);
    for (int i = 0; i < top_n; i++) {
        printf("#%d ", i + 1);
        mostrar_deportista(&arreglo[i]);
    }
}