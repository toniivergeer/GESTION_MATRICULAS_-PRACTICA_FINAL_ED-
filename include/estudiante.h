

#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H

#include <iostream>
#include <string>

using namespace std;

/* =========================
 Clase Estudiante
 ========================= */
class Estudiante {
    private:
        int id;
        string nombre;
    
    public:
        
        // Constructor por parámetros
        Estudiante(int id, const string& nombre);

        // Constructor de copia
        Estudiante(const Estudiante& otro);

        // Consultores
        int getId() const;
    
        string getNombre() const;

        friend ostream& operator<<(ostream& os, const Estudiante& estudiante);

        // Método para mostrar la información del estudiante
        void mostrar() const;

};



#endif