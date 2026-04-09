#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../incs/deportista.h"

// Arreglo de equipos para seleccionar aleatoriamente
const char *EQUIPOS[] = {"RedBull", "Ferrari", "Mercedes", "McLaren", "Alpine", "AstonMartin", "Williams"};
const int NUM_EQUIPOS = 7;

void generar_nombre_aleatorio(char *buffer, int max_len) {
    const char abecedario[] = "abcdefghijklmnopqrstuvwxyz";
    int len = 4 + rand() % (max_len - 5); // Longitud aleatoria entre 4 y max_len-1
    
    // Primera letra en mayúscula
    buffer[0] = abecedario[rand() % 26] - 32; 
    
    for (int i = 1; i < len; i++) {
        buffer[i] = abecedario[rand() % 26];
    }
    buffer[len] = '\0'; // Terminador de string en C
}

void generar_deportistas(Deportista *arreglo, int n) {
    for (int i = 0; i < n; i++) {
        arreglo[i].id = i + 1; // ID Autoincremental
        generar_nombre_aleatorio(arreglo[i].nombre, 12);
        strcpy(arreglo[i].equipo, EQUIPOS[rand() % NUM_EQUIPOS]);
        arreglo[i].puntaje = (float)(rand() % 1000) / 10.0; // Puntaje de 0.0 a 99.9
        arreglo[i].competencias = 10 + rand() % 90;         // Entre 10 y 100 competencias
    }
}

// Algoritmo Fisher-Yates para desordenar el arreglo
void mezclar_fisher_yates(Deportista *arreglo, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1); // Índice aleatorio entre 0 e i
        // Intercambio (Swap)
        Deportista temp = arreglo[i];
        arreglo[i] = arreglo[j];
        arreglo[j] = temp;
    }
}

void exportar_a_csv(Deportista *arreglo, int n, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error: No se pudo crear el archivo %s\n", filename);
        return;
    }
    
    // Escribir cabecera
    fprintf(file, "ID,Nombre,Equipo,Puntaje,Competencias\n");
    
    // Escribir datos
    for (int i = 0; i < n; i++) {
        fprintf(file, "%d,%s,%s,%.2f,%d\n",
                arreglo[i].id, arreglo[i].nombre,
                arreglo[i].equipo, arreglo[i].puntaje,
                arreglo[i].competencias);
    }
    fclose(file);
    printf("--> Datos exportados exitosamente a %s\n", filename);
}

int cargar_desde_csv(Deportista *arreglo, int max_n, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: No se pudo abrir el archivo %s\n", filename);
        return 0;
    }

    char linea[256];
    int contador = 0;

    // Leer y descartar la primera línea (la cabecera: ID,Nombre,Equipo...)
    fgets(linea, sizeof(linea), file);

    // Leer el archivo línea por línea hasta el final o hasta llegar a max_n
    while (fgets(linea, sizeof(linea), file) && contador < max_n) {
        // Parsear los datos separados por comas
        // %[^,] significa "lee todo hasta encontrar una coma"
        sscanf(linea, "%d,%[^,],%[^,],%f,%d",
               &arreglo[contador].id,
               arreglo[contador].nombre,
               arreglo[contador].equipo,
               &arreglo[contador].puntaje,
               &arreglo[contador].competencias);
        contador++;
    }

    fclose(file);
    printf("--> Se cargaron %d deportistas desde %s a la memoria.\n", contador, filename);
    return contador;
}