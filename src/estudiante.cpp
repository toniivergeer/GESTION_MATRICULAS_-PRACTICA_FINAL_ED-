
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

ostream& Estudiante::operator<<(ostream& os, const Estudiante& estudiante) {
    os << "Estudiante (ID): " << estudiante.getId() << "\n   Nombre: " << estudiante.getNombre() << "\n";
    return os;
}
