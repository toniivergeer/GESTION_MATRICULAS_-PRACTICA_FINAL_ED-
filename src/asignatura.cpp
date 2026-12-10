/**
 * @file asignatura.cpp
 * @brief Implementación de la clase Asignatura.
 * 
 * @author Fernando Molina Ríos, Jose Luis Martín García, Toni Verger Vallespir
 * @date 10/12/2026
 */

#include "asignatura.h"

#include <iostream>
#include <string>

using namespace std;


Asignatura::Asignatura(const string& nombre): nombre(nombre) {}



string Asignatura::getNombre() const{
    return nombre;
}

bool Asignatura::operator<(const Asignatura& otro) const {
    return this->getNombre() < otro.getNombre();
}


