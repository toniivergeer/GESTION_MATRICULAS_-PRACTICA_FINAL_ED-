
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

        ostream& operator<<(ostream& os, const Asignatura& asignatura) {
            os << "Asignatura - Nombre: " << asignatura.getNombre();
            return os;
        }

        // Método para mostrar la información de la asignatura
        void Asignatura::mostrar() const{
            cout << *this << endl;
        }
};


#endif
