#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "deportista.h"
#include "sort.h"
#include "search.h"
#include "utils.h"

void mostrar_primeros(Deportista *arreglo, int n, const char *titulo) {
    printf("\n%s\n", titulo);
    for (int i = 0; i < 5 && i < n; i++) {
        printf("id: %d | nombre: %s | equipo: %s | puntaje: %.2f | competencias: %d\n",
               arreglo[i].id,
               arreglo[i].nombre,
               arreglo[i].equipo,
               arreglo[i].puntaje,
               arreglo[i].competencias);
    }
}

void limpiar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

CampoOrden pedir_campo_orden(void) {
    int opcion_campo;

    printf("\npor que campo quieres ordenar?\n");
    printf("1. id\n");
    printf("2. nombre\n");
    printf("3. equipo\n");
    printf("4. puntaje\n");
    printf("5. competencias\n");
    printf("elige una opcion: ");

    if (scanf("%d", &opcion_campo) != 1) {
        limpiar_buffer();
        return 0;
    }

    if (opcion_campo < 1 || opcion_campo > 5) {
        return 0;
    }

    return (CampoOrden)opcion_campo;
}

const char *nombre_campo(CampoOrden campo) {
    switch (campo) {
        case CAMPO_ID:
            return "id";
        case CAMPO_NOMBRE:
            return "nombre";
        case CAMPO_EQUIPO:
            return "equipo";
        case CAMPO_PUNTAJE:
            return "puntaje";
        case CAMPO_COMPETENCIAS:
            return "competencias";
        default:
            return "desconocido";
    }
}

int main() {
    srand(time(NULL));

    int n = 50;
    int opcion;
    int id_buscado;
    int top_n;
    const char *archivo_db = "db/deportistas.csv";
    CampoOrden campo;

    Deportista *temp_deportistas = malloc(n * sizeof(Deportista));
    Deportista *mis_deportistas = malloc(n * sizeof(Deportista));
    Deportista *copia_deportistas = malloc(n * sizeof(Deportista));

    if (temp_deportistas == NULL || mis_deportistas == NULL || copia_deportistas == NULL) {
        printf("error al reservar memoria\n");
        free(temp_deportistas);
        free(mis_deportistas);
        free(copia_deportistas);
        return 1;
    }

    generar_deportistas(temp_deportistas, n);
    mezclar_fisher_yates(temp_deportistas, n);
    exportar_a_csv(temp_deportistas, n, archivo_db);

    do {
        printf("\n===== menu principal =====\n");
        printf("1. probar bubble sort\n");
        printf("2. probar insertion sort\n");
        printf("3. probar selection sort\n");
        printf("4. probar cocktail shaker sort\n");
        printf("5. mostrar primeros 5 desordenados\n");
        printf("6. buscar por id con busqueda secuencial\n");
        printf("7. buscar por id con busqueda binaria iterativa\n");
        printf("8. mostrar ranking top n por puntaje\n");
        printf("0. salir\n");
        printf("elige una opcion: ");

        if (scanf("%d", &opcion) != 1) {
            printf("entrada invalida\n");
            limpiar_buffer();
            opcion = -1;
            continue;
        }

        if (opcion >= 1 && opcion <= 8) {
            int total_cargados = cargar_desde_csv(mis_deportistas, n, archivo_db);

            if (total_cargados <= 0) {
                printf("no se pudieron cargar los datos\n");
                continue;
            }

            if (opcion == 5) {
                mostrar_primeros(mis_deportistas, total_cargados, "[desordenados]");
                continue;
            }

            if (opcion >= 1 && opcion <= 4) {
                campo = pedir_campo_orden();

                if (campo == 0) {
                    printf("campo invalido\n");
                    continue;
                }

                mostrar_primeros(mis_deportistas, total_cargados, "[antes de ordenar]");

                switch (opcion) {
                    case 1:
                        printf("\nordenando con bubble sort optimizado por %s...\n", nombre_campo(campo));
                        bubble_sort(mis_deportistas, total_cargados, campo);
                        break;

                    case 2:
                        printf("\nordenando con insertion sort por %s...\n", nombre_campo(campo));
                        insertion_sort(mis_deportistas, total_cargados, campo);
                        break;

                    case 3:
                        printf("\nordenando con selection sort optimizado por %s...\n", nombre_campo(campo));
                        selection_sort(mis_deportistas, total_cargados, campo);
                        break;

                    case 4:
                        printf("\nordenando con cocktail shaker sort por %s...\n", nombre_campo(campo));
                        cocktail_shaker_sort(mis_deportistas, total_cargados, campo);
                        break;
                }

                mostrar_primeros(mis_deportistas, total_cargados, "[despues de ordenar]");
                continue;
            }

            if (opcion == 6) {
                printf("\ningresa el id a buscar: ");
                if (scanf("%d", &id_buscado) != 1) {
                    printf("id invalido\n");
                    limpiar_buffer();
                    continue;
                }

                int posicion = busqueda_secuencial_por_id(mis_deportistas, total_cargados, id_buscado);

                if (posicion == -1) {
                    printf("\nno se encontro un deportista con id %d\n", id_buscado);
                } else {
                    printf("\ndeportista encontrado:\n");
                    mostrar_deportista(&mis_deportistas[posicion]);
                }

                continue;
            }

            if (opcion == 7) {
                printf("\ningresa el id a buscar: ");
                if (scanf("%d", &id_buscado) != 1) {
                    printf("id invalido\n");
                    limpiar_buffer();
                    continue;
                }

                bubble_sort(mis_deportistas, total_cargados, CAMPO_ID);

                int posicion = busqueda_binaria_iterativa_por_id(
                    mis_deportistas,
                    total_cargados,
                    id_buscado
                );

                if (posicion == -1) {
                    printf("\nno se encontro un deportista con id %d\n", id_buscado);
                } else {
                    printf("\ndeportista encontrado:\n");
                    mostrar_deportista(&mis_deportistas[posicion]);
                }

                continue;
            }

            if (opcion == 8) {
                printf("\ncuantos deportistas quieres ver en el ranking: ");
                if (scanf("%d", &top_n) != 1) {
                    printf("valor invalido\n");
                    limpiar_buffer();
                    continue;
                }

                if (top_n <= 0) {
                    printf("el valor debe ser mayor que 0\n");
                    continue;
                }

                copiar_arreglo(copia_deportistas, mis_deportistas, total_cargados);
                bubble_sort_por_puntaje_desc(copia_deportistas, total_cargados);
                mostrar_top_n(copia_deportistas, total_cargados, top_n);

                continue;
            }

        } else if (opcion != 0) {
            printf("opcion invalida\n");
        }

    } while (opcion != 0);

    free(temp_deportistas);
    free(mis_deportistas);
    free(copia_deportistas);

    printf("\nprograma finalizado\n");
    return 0;
}
