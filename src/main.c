#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "deportista.h"
#include "sort.h" // ¡Agregamos nuestro nuevo archivo de ordenamiento!

int main() {
    srand(time(NULL)); 
    int N = 50; 
    const char *archivo_db = "db/deportistas.csv";

    // 1. Generar base de datos
    Deportista *temp_deportistas = malloc(N * sizeof(Deportista));
    if(temp_deportistas != NULL) {
        generar_deportistas(temp_deportistas, N);
        mezclar_fisher_yates(temp_deportistas, N);
        exportar_a_csv(temp_deportistas, N, archivo_db);
        free(temp_deportistas);
    }

    // 2. Cargar datos
    printf("\n--- LEYENDO BASE DE DATOS ---\n");
    Deportista *mis_deportistas = malloc(N * sizeof(Deportista));
    if (mis_deportistas == NULL) return 1;

    int total_cargados = cargar_desde_csv(mis_deportistas, N, archivo_db);

    printf("\n[DESORDENADOS] Primeros 3 deportistas en memoria:\n");
    for(int i = 0; i < 3 && i < total_cargados; i++) {
        printf("ID: %d | Nombre: %s\n", mis_deportistas[i].id, mis_deportistas[i].nombre);
    }

    // ---------------------------------------------------------
    // PASO 3: ¡Ordenar los datos! (Fase 2)
    // ---------------------------------------------------------
    printf("\n--- ORDENANDO CON BUBBLE SORT ---\n");
    bubble_sort(mis_deportistas, total_cargados);

    printf("\n[ORDENADOS] Primeros 3 deportistas en memoria:\n");
    for(int i = 0; i < 3 && i < total_cargados; i++) {
        printf("ID: %d | Nombre: %s\n", mis_deportistas[i].id, mis_deportistas[i].nombre);
    }

    free(mis_deportistas);
    printf("\n¡Prueba de Ordenamiento completada!\n");
    return 0;
}