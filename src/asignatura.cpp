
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


