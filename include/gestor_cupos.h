
#ifndef GESTOR_CUPOS_H
#define GESTOR_CUPOS_H

#include <iostream>
#include <string>
#include <unordered_map>
#include <list>

using namespace std;



struct InfoCupo {
    int plazas; // Número de plazas disponibles (-1 = ilimitadas)
    list<int> estudiantesEnEspera; // Lista de IDs de estudiantes en espera
    int ocupadas; // Número de plazas ocupadas

    InfoCupo(int p = -1) : plazas(p), ocupadas(0) {}
};



enum classs ResultadoOcupar {
    MATRICULADO,
    EN_ESPERA,
    YA_EN_ESPERA
};



class GestorCupos {
    private:
        unordered_map<string, InfoCupo> cupos; 

        /**
         * @brief Busca la información de cupo de una asignatura.
         * @param asignatura Nombre de la asignatura.
         * @return Referencia a la información de cupo de la asignatura.
         * @throws invalid_argument Si la asignatura no está registrada en el gestor de cupos.
         */
        infoCupo& obtener(const string& asignatura);

        /**
         * @brief Versión constante de obtener().
         * @param asignatura Nombre de la asignatura.
         * @return Referencia constante a la información de cupo de la asignatura.
         * @throws invalid_argument Si la asignatura no está registrada en el gestor de cupos.
         */
        const infoCupo& obtener(const string& asignatura) const;

    public:

        /**
         * @brief Registra una nueva asignatura en el gestor de cupos.
         * @param asignatura Nombre de la asignatura.
         * @param plazas Número de plazas disponibles para la asignatura (-1 = ilimitadas).
         * @pre La asignatura no debe estar previamente registrada en el gestor de cupos.
         * @post La asignatura queda registrada con el número de plazas especificado.
         * @throws invalid_argument Si la asignatura ya estaba registrada.
         */
        void registrarAsignatura(const string& asignatura, int plazas = -1);

        /**
         * @brief Modifica el número de plazas de una asignatura.
         * @param asignatura Nombre de la asignatura.
         * @param plazas Nuevo número de plazas  (-1 = ilimitadas).
         * @pre la asignatura debe estar registrada.
         * @pre \a plazas debe ser mayor o igual que las plazas ocupadas, o -1.
         */
        void estableceCupo(const string& asignatura, int plazas);

        /**
         * @brief Comprueba si una asignatura tiene alguna plaza libre.
         * @param asignatura Nombre de la asignatura.
         * @pre la asignatura debe estar registrada
         * @return true si hay plaza disponible, false en caso contrario.
         * @throws invalid_argument Si la asignatura no está registrada en el gestor de cupos.
         */
        bool hayPlaza(const string& asignatura) const;

        /**
         * @brief Intenta ocupar una plaza para un estudiante.
         * @param id ID del estudiante.
         * @param asignatura Nombre de la asignatura.
         * @pre la asignatura debe estar registrada
         * @pre El estudiante no debe estar ya matriculado en la asignatura.
         * @return MATRICULADO, EN_ESPERA o YA_EN_ESPERA ún el resultado.
         * @throws invalid_argument Si la asignatura no está registrada en el gestor de cupos.
         */
        ResultadoOcupar intentarOcupar(int id, const string& asignatura);

        /**
         * @brief Libera una plaza de la asignatura y promociona al primero de la espera.
         * @param asignatura Nombre de la asignatura.
         * @pre la asignatura debe estar registrada y tener, como mínimo, una plaza ocupada.
         * @post Si hay algún estudiante en espera, se elimina de la lista 
         * y la plaza pasa directamente para dicho estudiante (ocupadas no cambia). Si no, ocupadas
         * disminuye en 1 unidad.
         * @return ID del estudiante promocionado, o -1 si no había nadie en espera.
         * @throws invalid_argument si no está registrada.
         * @throws invalid_argument si no hay plazas ocupadas en la asignatura.
         */
        int liberarPlaza(const string& asignatura);

        /**
         * @brief Promociona al primero de la espera si hay plaza libre.
         * @note Se usa tras ampliar el cupo: SistemaAvanzado llama en bucle hasta que devuelva -1, 
         * matriculando en la base a cada ID devuelto.
         * 
         * @param asignatura Nombre de la asignatura.
         * @pre la asignatura ya debe estar registrada.
         * @post Si había plaza y alguien esperando, sale de la lista y ocupadas aumenta en 1 unidad.
         * @return true si el estudiante estan en la espera, false en caso contrario.
         * @throws invalid_argument si la asignatura no está registrada.
         */
        int promocionar(const string& asignatura);

}

#endif // GESTOR_CUPOS_H