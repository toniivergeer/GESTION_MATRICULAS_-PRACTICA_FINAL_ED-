/**
 * @file asignatura.h
 * @brief Declaración de la clase Asignatura.
 * 
 * @author Fernando Molina Ríos, Jose Luis Martín García, Toni Verger Vallespir
 * @date 10/12/2026
 */

#ifndef ASIGNATURA_H
#define ASIGNATURA_H

#include <string>

using namespace std;

/**
 * @class Asignatura
 * @brief Representa una asignatura universitaria.
 */
class Asignatura {
    private:
        string nombre;
    
    public:

        /**
         * @brief Constructor por parámetros de la clase Asignatura.
         * @param nombre El nombre de la asignatura.
         * @post Se crea un objeto Asignatura con el nombre proporcionado.
         */
        Asignatura(const string& nombre);

        /**
         * @brief Devuelve el nombre de la asignatura.
         * @return Nombre de la asignatura.
         */
        string getNombre() const;

        /**
         * @brief Sobrecarga del operador de comparación menor que (<) para la clase Asignatura.
         * @param otro Asignatura a comparar con this.
         * @return true si el nombre de this es menor que el nombre de \a otro, false en caso contrario.
         */
        bool operator<(const Asignatura& otro) const;

};


#endif
