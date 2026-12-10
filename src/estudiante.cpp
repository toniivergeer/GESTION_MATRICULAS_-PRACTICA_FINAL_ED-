/**
 * @file estudiante.cpp
 * @brief Implementación de la clase Estudiante.
 * 
 * @author Fernando Molina Ríos, Jose Luis Martín García, Toni Verger Vallespir
 * @date 10/12/2026
 */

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
    os << "Estudiante (ID): " << estudiante.getId() << "\n   Nombre: " << estudiante.getNombre() << "\n";
    return os;
}

bool Estudiante::operator<(const Estudiante& otro) const {
    return this->getId() < otro.getId();
}

Estudiante& Estudiante::operator=(const Estudiante& otro) {
    if (this != &otro) {
        this->id = otro.id;
        this->nombre = otro.nombre;
    }
    return *this;
}
