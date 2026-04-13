#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "deportista.h"
#include "sort.h"

int main() {
    srand(time(NULL));
    int N = 50;
    const char *archivo_db = "db/deportistas.csv";

    // generar base de datos
    Deportista *temp_deportistas = malloc(N * sizeof(Deportista));
    if(temp_deportistas != NULL) {
        generar_deportistas(temp_deportistas, N);
        mezclar_fisher_yates(temp_deportistas, N);
        exportar_a_csv(temp_deportistas, N, archivo_db);
        free(temp_deportistas);
    }

    // cargar datos
    printf("\n--- LEYENDO BASE DE DATOS ---\n");
    Deportista *mis_deportistas = malloc(N * sizeof(Deportista));
    if (mis_deportistas == NULL) return 1;

    int total_cargados = cargar_desde_csv(mis_deportistas, N, archivo_db);

    printf("\n[DESORDENADOS] Primeros 3 deportistas en memoria:\n");
    for(int i = 0; i < 3 && i < total_cargados; i++) {
        printf("ID: %d | Nombre: %s\n", mis_deportistas[i].id, mis_deportistas[i].nombre);
    }

    printf("\n--- ORDENANDO CON COCKTAIL SHAKER SORT ---\n");
    cocktail_shaker_sort(mis_deportistas, total_cargados);

    printf("\n[ORDENADOS] Primeros 3 deportistas en memoria:\n");
    for(int i = 0; i < 3 && i < total_cargados; i++) {
        printf("ID: %d | Nombre: %s\n", mis_deportistas[i].id, mis_deportistas[i].nombre);
    }

    free(mis_deportistas);
    printf("\nprueba de ordenamiento completada\n");
    return 0;
}
