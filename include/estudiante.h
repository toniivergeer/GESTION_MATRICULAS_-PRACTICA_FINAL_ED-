/**
 * @file estudiante.h
 * @brief Declaración de la clase Estudiante.
 * 
 * @author Fernando Molina Ríos, Jose Luis Martín García, Toni Verger Vallespir
 * @date 10/12/2026
 */

#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H

#include <iostream>
#include <string>

using namespace std;

/**
 * @class Estudiante
 * @brief Representa un estudiante de la universidad.
 */
class Estudiante {
    private:
        int id;
        string nombre;
    
    public:
        
        /**
         * @brief Constructor por parámetros de la clase Estudiante.
         * @param id El ID del estudiante.
         * @param nombre El nombre del estudiante.
         * @post Se crea un objeto Estudiante con el ID y nombre proporcionados.
         */
        Estudiante(int id, const string& nombre);

        /**
         * @brief Constructor de copia de la clase Estudiante.
         * @param otro El objeto Estudiante a copiar.
         * @post Se crea un nuevo objeto Estudiante con los mismos valores que \a otro.
         */
        Estudiante(const Estudiante& otro);

        /**
         * @brief Devuelve el ID del estudiante.
         * @return ID del estudiante.
         */
        int getId() const;

        /**
         * @brief Devuelve el nombre del estudiante.
         * @return Nombre del estudiante.
         */
        string getNombre() const;

        /**
         * @brief Sobrecarga del operador de salida.
         * @param os El flujo de salida.
         * @param estudiante El objeto Estudiante a mostrar.
         * @post Se mostrará en la salida la información del estudiante.
         * @return El flujo de salida con la información del estudiante.
         */
        friend ostream& operator<<(ostream& os, const Estudiante& estudiante);

        /**
         * @brief Sobrecarga del operador de comparación menor que (<) para la clase Estudiante.
         * @param otro Estudiante a comparar con this.
         * @return true si el ID de this es menor que el ID de \a otro, false en caso contrario.
         */
        bool operator<(const Estudiante& otro) const; 

        /**
         * @brief Sobrecarga del operador de asignación para la clase Estudiante.
         * @param otro Estudiante a asignar a this.
         * @return Referencia al objeto Estudiante asignado.
         */
        Estudiante& operator=(const Estudiante& otro);

};

#endif