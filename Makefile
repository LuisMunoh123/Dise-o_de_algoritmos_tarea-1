# Variables del compilador
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iincs

# Archivos listados explícitamente (a prueba de fallos en Windows)
OBJS = obj/main.o obj/deportista.o obj/sort.o obj/search.o obj/utils.o
EXEC = build/proyecto1.exe

# Regla por defecto
all: prepare $(EXEC)

# Compilar el ejecutable final
$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

# Compilar cada .c en su .o correspondiente
obj/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Regla para asegurar que las carpetas existen en Windows
prepare:
	-mkdir obj build db plots docs 2> NUL

# Regla para compilar y ejecutar
run: all
	$(EXEC)

# Limpiar archivos compilados
clean:
	-del /Q obj\*.o build\*.exe 2> NUL