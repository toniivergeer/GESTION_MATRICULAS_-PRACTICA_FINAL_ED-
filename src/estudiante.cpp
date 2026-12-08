
#include "estudiante.h"
#include <iostream>
#include <string>

using namespace std;

Estudiante::Estudiante(int id, const string& nombre) 
    : id(id), nombre(nombre) {}

Estudiante::Estudiante(const Estudiante& otro) 
    : id(otro.id), nombre(otro.nombre) {}

int Estudiante::getId() const {
    return id;
}

string Estudiante::getNombre() const {
    return nombre;
}

void Estudiante::mostrar() const {
    cout << "Estudiante - ID: " << id << ", Nombre: " << nombre << endl;
}