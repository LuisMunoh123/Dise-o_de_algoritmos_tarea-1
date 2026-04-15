#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "deportista.h"
#include "sort.h"
#include "search.h"
#include "utils.h"

void mostrar_primeros(Deportista *arreglo, int n, const char *titulo) {
    printf("\n%s\n", titulo);
    printf("+-------+--------------+--------------+--------+-------+\n");
    printf("| %5s | %-12s | %-12s | %-6s | %5s |\n", "ID", "Nombre", "Equipo", "Ptj.", "Comp.");
    printf("+-------+--------------+--------------+--------+-------+\n");
    for (int i = 0; i < 20 && i < n; i++) {
        printf("| %5d | %-12s | %-12s | %6.2f | %5d |\n",
               arreglo[i].id,
               arreglo[i].nombre,
               arreglo[i].equipo,
               arreglo[i].puntaje,
               arreglo[i].competencias);
    }
    printf("+-------+--------------+--------------+--------+-------+\n");
}

void limpiar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

CampoOrden pedir_campo_orden(void) {
    int opcion_campo;

    printf("\n-- Ordenar por campo --\n");
    printf("  1. ID\n");
    printf("  2. Nombre\n");
    printf("  3. Equipo\n");
    printf("  4. Puntaje\n");
    printf("  5. Competencias\n");
    printf("Elige una opcion: ");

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

void invertir_arreglo(Deportista *arreglo, int n) {
    int i = 0;
    int j = n - 1;

    while (i < j) {
        Deportista temp = arreglo[i];
        arreglo[i] = arreglo[j];
        arreglo[j] = temp;
        i++;
        j--;
    }
}

const char *nombre_algoritmo_sort(int algoritmo) {
    switch (algoritmo) {
        case 1:
            return "bubble";
        case 2:
            return "insertion";
        case 3:
            return "selection";
        case 4:
            return "cocktail";
        default:
            return "desconocido";
    }
}

const char *nombre_caso_ordenamiento(int caso) {
    switch (caso) {
        case 1:
            return "mejor";
        case 2:
            return "promedio";
        case 3:
            return "peor";
        default:
            return "desconocido";
    }
}

void preparar_caso_ordenamiento(Deportista *arreglo, int n, int caso) {
    generar_deportistas(arreglo, n);

    if (caso == 1) {
        bubble_sort(arreglo, n, CAMPO_ID);
    } else if (caso == 2) {
        mezclar_fisher_yates(arreglo, n);
    } else if (caso == 3) {
        bubble_sort(arreglo, n, CAMPO_ID);
        invertir_arreglo(arreglo, n);
    }
}

double medir_tiempo_sort(Deportista *arreglo, int n, int algoritmo) {
    clock_t inicio = clock();
    clock_t fin;

    switch (algoritmo) {
        case 1:
            bubble_sort(arreglo, n, CAMPO_ID);
            break;
        case 2:
            insertion_sort(arreglo, n, CAMPO_ID);
            break;
        case 3:
            selection_sort(arreglo, n, CAMPO_ID);
            break;
        case 4:
            cocktail_shaker_sort(arreglo, n, CAMPO_ID);
            break;
    }

    fin = clock();
    return ((double)(fin - inicio) * 1000.0) / CLOCKS_PER_SEC;
}

double medir_tiempo_busqueda_secuencial(Deportista *arreglo, int n, int id_buscado) {
    clock_t inicio = clock();
    clock_t fin;

    busqueda_secuencial_por_id(arreglo, n, id_buscado);

    fin = clock();
    return ((double)(fin - inicio) * 1000.0) / CLOCKS_PER_SEC;
}

double medir_tiempo_busqueda_binaria(Deportista *arreglo, int n, int id_buscado) {
    clock_t inicio = clock();
    clock_t fin;

    busqueda_binaria_iterativa_por_id(arreglo, n, id_buscado);

    fin = clock();
    return ((double)(fin - inicio) * 1000.0) / CLOCKS_PER_SEC;
}

void ejecutar_benchmark_ordenamientos(const char *archivo_salida) {
    int tamanos[] = {1000, 3000, 5000, 7000,9000,11000,13000,15000,17000,19000};
    int cantidad_tamanos = 10;
    int repeticiones = 10;

    FILE *archivo = fopen(archivo_salida, "w");
    if (archivo == NULL) {
        printf("no se pudo crear %s\n", archivo_salida);
        return;
    }

    fprintf(archivo, "algoritmo,caso,n,repeticion,tiempo_ms\n");

    for (int t = 0; t < cantidad_tamanos; t++) {
        int n = tamanos[t];
        Deportista *base = malloc(n * sizeof(Deportista));
        Deportista *copia = malloc(n * sizeof(Deportista));

        if (base == NULL || copia == NULL) {
            printf("error al reservar memoria para benchmark de ordenamientos\n");
            free(base);
            free(copia);
            fclose(archivo);
            return;
        }

        for (int caso = 1; caso <= 3; caso++) {
            for (int rep = 1; rep <= repeticiones; rep++) {
                preparar_caso_ordenamiento(base, n, caso);

                for (int algoritmo = 1; algoritmo <= 4; algoritmo++) {
                    copiar_arreglo(copia, base, n);
                    double tiempo_ms = medir_tiempo_sort(copia, n, algoritmo);

                    fprintf(archivo, "%s,%s,%d,%d,%.6f\n",
                            nombre_algoritmo_sort(algoritmo),
                            nombre_caso_ordenamiento(caso),
                            n,
                            rep,
                            tiempo_ms);
                }
            }
        }

        free(base);
        free(copia);
    }

    fclose(archivo);
    printf("\nbenchmark de ordenamientos exportado en: %s\n", archivo_salida);
}

void ejecutar_benchmark_busquedas(const char *archivo_salida) {
    int tamanos[] = {1000, 3000, 5000, 7000,9000,11000,13000,15000,17000,19000};
    int cantidad_tamanos = 10;
    int repeticiones = 10;

    FILE *archivo = fopen(archivo_salida, "w");
    if (archivo == NULL) {
        printf("no se pudo crear %s\n", archivo_salida);
        return;
    }

    fprintf(archivo, "algoritmo,caso,n,repeticion,tiempo_ms\n");

    for (int t = 0; t < cantidad_tamanos; t++) {
        int n = tamanos[t];
        int id_buscado = n + 1;

        Deportista *arreglo = malloc(n * sizeof(Deportista));

        if (arreglo == NULL) {
            printf("error al reservar memoria para benchmark de busquedas\n");
            fclose(archivo);
            return;
        }

        for (int rep = 1; rep <= repeticiones; rep++) {
            generar_deportistas(arreglo, n);
            mezclar_fisher_yates(arreglo, n);

            double tiempo_seq = medir_tiempo_busqueda_secuencial(arreglo, n, id_buscado);
            fprintf(archivo, "secuencial,peor,%d,%d,%.6f\n", n, rep, tiempo_seq);

            bubble_sort(arreglo, n, CAMPO_ID);

            double tiempo_bin = medir_tiempo_busqueda_binaria(arreglo, n, id_buscado);
            fprintf(archivo, "binaria_iterativa,peor,%d,%d,%.6f\n", n, rep, tiempo_bin);
        }

        free(arreglo);
    }

    fclose(archivo);
    printf("\nbenchmark de busquedas exportado en: %s\n", archivo_salida);
}

int redimensionar_arreglos(
    Deportista **temp_deportistas,
    Deportista **mis_deportistas,
    Deportista **copia_deportistas,
    int nuevo_n
) {
    Deportista *nuevo_temp = malloc(nuevo_n * sizeof(Deportista));
    Deportista *nuevo_mis = malloc(nuevo_n * sizeof(Deportista));
    Deportista *nuevo_copia = malloc(nuevo_n * sizeof(Deportista));

    if (nuevo_temp == NULL || nuevo_mis == NULL || nuevo_copia == NULL) {
        free(nuevo_temp);
        free(nuevo_mis);
        free(nuevo_copia);
        return 0;
    }

    free(*temp_deportistas);
    free(*mis_deportistas);
    free(*copia_deportistas);

    *temp_deportistas = nuevo_temp;
    *mis_deportistas = nuevo_mis;
    *copia_deportistas = nuevo_copia;

    return 1;
}

void generar_base_y_guardar(Deportista *temp_deportistas, int n, const char *archivo_db) {
    generar_deportistas(temp_deportistas, n);
    mezclar_fisher_yates(temp_deportistas, n);
    exportar_a_csv(temp_deportistas, n, archivo_db);
}

int main() {
    srand(time(NULL));

    int n_actual = 50;
    int opcion;
    int id_buscado;
    int top_n;
    int nuevo_n;
    const char *archivo_db = "db/deportistas.csv";
    CampoOrden campo;

    Deportista *temp_deportistas = malloc(n_actual * sizeof(Deportista));
    Deportista *mis_deportistas = malloc(n_actual * sizeof(Deportista));
    Deportista *copia_deportistas = malloc(n_actual * sizeof(Deportista));

    if (temp_deportistas == NULL || mis_deportistas == NULL || copia_deportistas == NULL) {
        printf("error al reservar memoria\n");
        free(temp_deportistas);
        free(mis_deportistas);
        free(copia_deportistas);
        return 1;
    }

    generar_base_y_guardar(temp_deportistas, n_actual, archivo_db);

    do {
        printf("\n========================================\n");
        printf("           MENU PRINCIPAL\n");
        printf("========================================\n");
        printf(" Deportistas en base: %d\n\n", n_actual);
        printf("  -- Ordenamiento --\n");
        printf("   1. Ordenar con Bubble Sort\n");
        printf("   2. Ordenar con Insertion Sort\n");
        printf("   3. Ordenar con Selection Sort\n");
        printf("   4. Ordenar con Cocktail Shaker Sort\n\n");
        printf("  -- Visualizacion --\n");
        printf("   5. Listar deportistas (desordenados)\n\n");
        printf("  -- Busqueda por ID --\n");
        printf("   6. Busqueda Secuencial\n");
        printf("   7. Busqueda Binaria Iterativa\n\n");
        printf("  -- Ranking --\n");
        printf("   8. Ver Top N por puntaje\n\n");
        printf("  -- Benchmarks --\n");
        printf("   9. Ejecutar benchmark de ordenamientos\n");
        printf("  10. Ejecutar benchmark de busquedas\n\n");
        printf("  -- Datos --\n");
        printf("  11. Generar nueva base de datos\n\n");
        printf("   0. Salir\n");
        printf("========================================\n");
        printf("Elige una opcion: ");

        if (scanf("%d", &opcion) != 1) {
            printf("Entrada invalida.\n");
            limpiar_buffer();
            opcion = -1;
            continue;
        }

        if (opcion == 9) {
            ejecutar_benchmark_ordenamientos("db/benchmark_ordenamientos.csv");
            continue;
        }

        if (opcion == 10) {
            ejecutar_benchmark_busquedas("db/benchmark_busquedas.csv");
            continue;
        }

        if (opcion == 11) {
            printf("\nCuantos deportistas quieres generar: ");
            if (scanf("%d", &nuevo_n) != 1) {
                printf("Valor invalido.\n");
                limpiar_buffer();
                continue;
            }

            if (nuevo_n <= 0) {
                printf("La cantidad debe ser mayor que 0.\n");
                continue;
            }

            if (!redimensionar_arreglos(
                    &temp_deportistas,
                    &mis_deportistas,
                    &copia_deportistas,
                    nuevo_n)) {
                printf("No se pudo redimensionar la memoria.\n");
                continue;
            }

            n_actual = nuevo_n;
            generar_base_y_guardar(temp_deportistas, n_actual, archivo_db);
            printf("\nBase regenerada correctamente con %d deportistas.\n", n_actual);
            continue;
        }

        if (opcion >= 1 && opcion <= 8) {
            int total_cargados = cargar_desde_csv(mis_deportistas, n_actual, archivo_db);

            if (total_cargados <= 0) {
                printf("No se pudieron cargar los datos.\n");
                continue;
            }

            if (opcion == 5) {
                mostrar_primeros(mis_deportistas, total_cargados, "Lista actual (desordenada):");
                continue;
            }

            if (opcion >= 1 && opcion <= 4) {
                campo = pedir_campo_orden();

                if (campo == 0) {
                    printf("Campo invalido.\n");
                    continue;
                }

                mostrar_primeros(mis_deportistas, total_cargados, "Antes de ordenar:");

                switch (opcion) {
                    case 1:
                        printf("\nOrdenando con Bubble Sort por %s...\n", nombre_campo(campo));
                        bubble_sort(mis_deportistas, total_cargados, campo);
                        break;

                    case 2:
                        printf("\nOrdenando con Insertion Sort por %s...\n", nombre_campo(campo));
                        insertion_sort(mis_deportistas, total_cargados, campo);
                        break;

                    case 3:
                        printf("\nOrdenando con Selection Sort por %s...\n", nombre_campo(campo));
                        selection_sort(mis_deportistas, total_cargados, campo);
                        break;

                    case 4:
                        printf("\nOrdenando con Cocktail Shaker Sort por %s...\n", nombre_campo(campo));
                        cocktail_shaker_sort(mis_deportistas, total_cargados, campo);
                        break;
                }

                mostrar_primeros(mis_deportistas, total_cargados, "Resultado del ordenamiento:");
                continue;
            }

            if (opcion == 6) {
                printf("\nIngresa el ID a buscar: ");
                if (scanf("%d", &id_buscado) != 1) {
                    printf("ID invalido.\n");
                    limpiar_buffer();
                    continue;
                }

                {
                    int posicion = busqueda_secuencial_por_id(mis_deportistas, total_cargados, id_buscado);

                    if (posicion == -1) {
                        printf("\nNo se encontro un deportista con ID %d.\n", id_buscado);
                    } else {
                        printf("\nDeportista encontrado:\n");
                        printf("+-------+--------------+--------------+--------+-------+\n");
                        printf("| %5s | %-12s | %-12s | %-6s | %5s |\n", "ID", "Nombre", "Equipo", "Ptj.", "Comp.");
                        printf("+-------+--------------+--------------+--------+-------+\n");
                        mostrar_deportista(&mis_deportistas[posicion]);
                        printf("+-------+--------------+--------------+--------+-------+\n");
                    }
                }

                continue;
            }

            if (opcion == 7) {
                printf("\nIngresa el ID a buscar: ");
                if (scanf("%d", &id_buscado) != 1) {
                    printf("ID invalido.\n");
                    limpiar_buffer();
                    continue;
                }

                bubble_sort(mis_deportistas, total_cargados, CAMPO_ID);

                {
                    int posicion = busqueda_binaria_iterativa_por_id(
                        mis_deportistas,
                        total_cargados,
                        id_buscado
                    );

                    if (posicion == -1) {
                        printf("\nNo se encontro un deportista con ID %d.\n", id_buscado);
                    } else {
                        printf("\nDeportista encontrado:\n");
                        printf("+-------+--------------+--------------+--------+-------+\n");
                        printf("| %5s | %-12s | %-12s | %-6s | %5s |\n", "ID", "Nombre", "Equipo", "Ptj.", "Comp.");
                        printf("+-------+--------------+--------------+--------+-------+\n");
                        mostrar_deportista(&mis_deportistas[posicion]);
                        printf("+-------+--------------+--------------+--------+-------+\n");
                    }
                }

                continue;
            }

            if (opcion == 8) {
                printf("\nCuantos deportistas quieres ver en el ranking: ");
                if (scanf("%d", &top_n) != 1) {
                    printf("Valor invalido.\n");
                    limpiar_buffer();
                    continue;
                }

                if (top_n <= 0) {
                    printf("El valor debe ser mayor que 0.\n");
                    continue;
                }

                copiar_arreglo(copia_deportistas, mis_deportistas, total_cargados);
                bubble_sort_por_puntaje_desc(copia_deportistas, total_cargados);
                mostrar_top_n(copia_deportistas, total_cargados, top_n);

                continue;
            }
        } else if (opcion != 0) {
            printf("Opcion invalida.\n");
        }

    } while (opcion != 0);

    free(temp_deportistas);
    free(mis_deportistas);
    free(copia_deportistas);

    printf("\nprograma finalizado\n");
    return 0;
}
