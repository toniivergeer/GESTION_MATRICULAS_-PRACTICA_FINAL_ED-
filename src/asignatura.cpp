
#include "asignatura.h"

#include <iostream>
#include <string>

using namespace std;

class Asignatura {
    private:
        string nombre;
    
    public:
        // Constructor por parámetros
        Asignatura::Asignatura(const string& nombre): nombre(nombre) {}

        // Consultor Nombre
        string Asignatura::getNombre() const{
            return nombre;
        }

        // Método para mostrar la información de la asignatura
        void Asignatura::mostrar() const{
            cout << "Asignatura - Nombre: " << nombre << endl;
        }
};


#endif
