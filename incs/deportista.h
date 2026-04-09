#ifndef DEPORTISTA_H
#define DEPORTISTA_H

#define MAX_STR 50

// Estructura solicitada en el proyecto
typedef struct {
    int id;
    char nombre[MAX_STR];
    char equipo[MAX_STR];
    float puntaje;
    int competencias;
} Deportista;

// Prototipos de las funciones que programaremos
void generar_nombre_aleatorio(char *buffer, int max_len);
void generar_deportistas(Deportista *arreglo, int n);
void mezclar_fisher_yates(Deportista *arreglo, int n);
void exportar_a_csv(Deportista *arreglo, int n, const char *filename);
int cargar_desde_csv(Deportista *arreglo, int max_n, const char *filename);

#endif