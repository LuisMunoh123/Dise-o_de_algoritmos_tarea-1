# Variables del compilador
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iincs

# ¡AQUI ESTA LA MAGIA! Listamos todos los objetos que necesitamos unir
OBJS = obj/main.o obj/deportista.o obj/sort.o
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