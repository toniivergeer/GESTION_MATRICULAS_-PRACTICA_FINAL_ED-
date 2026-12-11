# Autores: Fernando Molina Ríos, Jose Luis Martín García y Toni Verger Vallespir
# Date: 10/12/2026
# Note: Para la creación del Makefile nos hemos servido de un LLM que nos ha ayudado a comprenderlo y configurarlo

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
INCLUDES = -Iinclude

SRC = src/asignatura.cpp \
      src/estudiante.cpp \
      src/gestor_cupos.cpp \
      src/sistema_matriculas.cpp \
      src/main.cpp

ifeq ($(OS),Windows_NT)
    TARGET = programa.exe
else
    TARGET = programa
endif

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)