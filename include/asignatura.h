
#ifndef ASIGNATURA_H
#define ASIGNATURA_H

#include <string>

using namespace std;

class Asignatura {
    private:
        string nombre;
    
    public:
        Asignatura(const string& nombre);

        string getNombre() const;

        void mostrar() const;
};


#endif
