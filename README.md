# Tarea 1 - Diseño de Algoritmos

Proyecto desarrollado en lenguaje C para la asignatura **Diseño de Algoritmos**.  
El sistema permite generar, almacenar, ordenar y buscar información de deportistas, además de realizar mediciones experimentales para comparar el rendimiento de distintos algoritmos de ordenamiento y búsqueda.

## Integrantes

- Matias Agustinos
- Oscar Cifuentes
- Luis Muñoz

## Descripción del proyecto

El programa trabaja con registros de deportistas que contienen los siguientes campos:

- id
- nombre
- equipo
- puntaje
- competencias

A partir de estos datos, el sistema permite:

- generar automáticamente una base de deportistas
- mezclar los registros con fisher-yates
- exportar e importar datos en formato csv
- ordenar por distintos campos
- buscar deportistas por id
- mostrar un ranking top n según puntaje
- exportar benchmarks de ordenamientos y búsquedas para su posterior análisis

## Algoritmos implementados

### Ordenamiento

- bubble sort optimizado
- insertion sort
- selection sort optimizado
- cocktail shaker sort

### Búsqueda

- búsqueda secuencial
- búsqueda binaria iterativa

## Funcionalidades principales

El sistema incluye un menú de línea de comandos que permite:

- probar los algoritmos de ordenamiento
- elegir el campo por el cual ordenar:
  - id
  - nombre
  - equipo
  - puntaje
  - competencias
- mostrar una vista previa de registros cargados
- buscar por id con búsqueda secuencial
- buscar por id con búsqueda binaria iterativa
- mostrar ranking top n por puntaje
- generar una nueva base de datos con la cantidad de deportistas indicada por el usuario
- exportar benchmarks de ordenamientos
- exportar benchmarks de búsquedas

## Estructura del proyecto

```text
.
├── Makefile
├── README.md
├── graficar_benchmarks.gp
├── src/
│   ├── deportista.c
│   ├── main.c
│   ├── search.c
│   ├── sort.c
│   └── utils.c
├── incs/
│   ├── deportista.h
│   ├── search.h
│   ├── sort.h
│   └── utils.h
├── db/
│   ├── deportistas.csv
│   ├── benchmark_ordenamientos.csv
│   └── benchmark_busquedas.csv
├── plots/
│   └── graficos generados por gnuplot
├── obj/
├── build/
└── docs/
