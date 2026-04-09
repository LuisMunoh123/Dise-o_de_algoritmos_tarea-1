#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../incs/deportista.h"

int main() {
    // Inicializar la semilla de números aleatorios para que cambie en cada ejecución
    srand(time(NULL)); 

    int N = 50; // Vamos a probar generando 50 deportistas

    // Pedimos memoria para nuestro arreglo
    Deportista *mis_deportistas = malloc(N * sizeof(Deportista));
    if (mis_deportistas == NULL) {
        printf("Error de memoria.\n");
        return 1;
    }

    printf("1. Generando %d deportistas...\n", N);
    generar_deportistas(mis_deportistas, N);

    printf("2. Mezclando con algoritmo Fisher-Yates...\n");
    mezclar_fisher_yates(mis_deportistas, N);

    printf("3. Guardando en archivo CSV...\n");
    // Lo guardamos en la carpeta db que creamos en la Fase 0
    exportar_a_csv(mis_deportistas, N, "db/deportistas.csv");

    // Liberamos la memoria
    free(mis_deportistas);
    
    printf("\n¡Prueba de la Fase 1 completada!\n");
    return 0;
}