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