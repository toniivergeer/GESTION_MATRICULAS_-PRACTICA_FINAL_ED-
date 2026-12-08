

#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H

#include <iostream>
#include <string>
#include <map>
#include <set>
using namespace std;

/* =========================
 Clase Estudiante
 ========================= */
class Estudiante {
    private:
        int id;
        string nombre;
    
    public:
        
        Estudiante(int id, const string& nombre);

        int getId() const;
    
        string getNombre() const;

        void mostrar() const;

};

#endif