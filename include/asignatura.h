
#ifndef ASIGNATURA_H
#define ASIGNATURA_H

#include <string>

using namespace std;

class Asignatura {
    private:
        string nombre;
    
    public:

        // Constructor por parámetros
        Asignatura(const string& nombre);

        // Consultor Nombre
        string getNombre() const;

        friend ostream& operator<<(ostream& os, const Asignatura& asignatura);

        // Método para mostrar la información de la asignatura
        void mostrar() const;
};


#endif
