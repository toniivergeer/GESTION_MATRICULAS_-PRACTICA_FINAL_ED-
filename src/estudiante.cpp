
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

ostream& operator<<(ostream& os, const Estudiante& estudiante) {
    os << "Estudiante - ID: " << estudiante.getId() << ", Nombre: " << estudiante.getNombre();
    return os;
}

void Estudiante::mostrar() const {
    cout << *this << endl;
}