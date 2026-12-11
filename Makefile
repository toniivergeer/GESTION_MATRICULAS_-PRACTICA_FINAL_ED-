# Autores: Fernando Molina Ríos, Jose Luis Martín García y Toni Verger Vallespir
# Date: 10/12/2026
# Note: Para la creación del Makefile nos hemos servido de un LLM que nos ha ayudado a comprenderlo y configurarlo

# Compilador que usamos para C++
CXX = g++ 

# Configuración de las opciones de compilación: usamos la estándar C++17 y avisos adicionales.
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic 

# Directorio donde se encuentran los archivos de cabecera, los .h
INCLUDES = -Iinclude 

# Archivos necesarios para la compilación
SRC = src/asignatura.cpp \
      src/estudiante.cpp \
      src/gestor_cupos.cpp \
      src/sistema_matriculas.cpp \
      src/main.cpp

# Esto nos ha ayudado el LLM. Selecciona el nombre de ejecutable según el Sistema Operativo.
ifeq ($(OS),Windows_NT)
    TARGET = programa.exe
else
    TARGET = programa
endif

# Incidamos all clean y doc no son archivos, sino objetivos.
.PHONY: all clean doc

# Objetivo: compilar el programa
all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SRC) -o $(TARGET)

# Objetivo: generar o actualizar la documentación mediante Doxygen
doc:
	doxygen Doxyfile

# Objetivo: eliminar el ejecutable generado durante la compilación
clean: 
	rm -f $(TARGET)