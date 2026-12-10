/**
 * @file gestor_cupos.h
 * @brief Declaración de la clase GestorCupos.
 * 
 * @author Fernando Molina Ríos, Jose Luis Martín García, Toni Verger Vallespir
 * @date 10/12/2026
 */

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

/**
 * @class ResultadoOcupar.
 * @brief Gestiona el estado de la ocupación.
 */
enum class ResultadoOcupar {
    MATRICULADO,
    EN_ESPERA,
    YA_EN_ESPERA
};


/**
 * @class GestorCupos.
 * @brief Declaración de las estructuras y la clase GestorCupos.
 */
class GestorCupos {
    private:
        unordered_map<string, InfoCupo> cupos; 

        /**
         * @brief Busca la información de cupo de una asignatura.
         * @param asignatura Nombre de la asignatura.
         * @return Referencia a la información de cupo de la asignatura.
         * @throws invalid_argument Si la asignatura no está registrada en el gestor de cupos.
         */
        InfoCupo& obtener(const string& asignatura);

        /**
         * @brief Versión constante de obtener().
         * @param asignatura Nombre de la asignatura.
         * @return Referencia constante a la información de cupo de la asignatura.
         * @throws invalid_argument Si la asignatura no está registrada en el gestor de cupos.
         */
        const InfoCupo& obtener(const string& asignatura) const;

        /**
         * @brief Busca un estudiante en la lista de espera y devuelve su iterador.
         * @param id ID del estudiante.
         * @param info Información del cupo de la asignatura.
         * @return Iterador al estudiante si se encuentra, o al final de la lista si no está.
         */
        list<int>::iterator buscarEnEspera(int id, InfoCupo& info);

        /**
         * @brief Versión constante de buscarEnEspera().
         * @param id Identificador del estudiante.
         * @param info Información constante del cupo de la asignatura.
         * @return Iterador constante al estudiante si se encuentra, o al final de la lista si no está.
         */
        list<int>::const_iterator buscarEnEspera(int id, const InfoCupo& info) const;

        

        /**
         * @brief Comprueba si hay plazas disponibles en una asignatura.
         * @param info Información del cupo de la asignatura.
         * @return true si hay plazas disponibles o el cupo es ilimitado; false en caso contrario.
         */
        bool hayPlaza(const InfoCupo& info) const;

        /**
         * @brief Extrae al primer estudiante de la lista de espera.
         * @param info Información del cupo de la asignatura.
         * @return ID del estudiante extraído, o -1 si la lista está vacía.
         */
        int extraerPrimeroEspera(InfoCupo& info);

        /**
         * @brief Lanza un invalid_argument en caso que la asignatura no esté registrada.
         * @throws invalid_argument si la asignatura no está registrada.
         */
        void invalidNoRegistrada(const string& asignatura) const;

        /**
         * @brief Lanza un invalid_argument en caso que la asignatura ya esté registrada.
         * @throws invalid_argument si la asignatura ya está registrada.
         */
        void invalidYaRegistrada(const string& asignatura) const;

        /**
         * @brief Lanza un invalid_argument en caso que el número de plazas no sea válido.
         * @throws invalid_argument si plazas no es válido.
         */
        void invalidNumPlazas(int plazas) const;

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
         * @brief Elimina una asignatura del gestor junto con su lista de espera.
         * @param asignatura Nombre de la asignatura.
         * @pre La asignatura debe estar registrada.
         * @post La asignatura y su lista de espera desaparecen.
         * @throws invalid_argument si la asignatura no está registrada.
         */
        void eliminarAsignatura(const string& asignatura);

        /**
         * @brief Cambia el nombre de una asignatura conservando su cupo y su espera.
         * @param antiguo Nombre actual.
         * @param nuevo Nombre nuevo.
         * @pre Los parámetros deben ser distintos, y antiguo debe estar registrado y nuevo no.
         * @post La información de cupo pasa a la clave nuevo.
         * @throws invalid_argument si no se cumplen las precondiciones.
         */
        void renombrarAsignatura(const string& antiguo, const string& nuevo);

        /**
         * @brief Vacía las matrículas y la lista de espera de una asignatura.
         * @param nombre Nombre de la asignatura a vaciar.
         * @throw invalid_argument si la asignatura no está registrada.
         */
        void vaciarAsignatura(const string& nombre);
        /**
         * @brief Modifica el número de plazas de una asignatura.
         * @param asignatura Nombre de la asignatura.
         * @param plazas Nuevo número de plazas  (-1 = ilimitadas).
         * @pre la asignatura debe estar registrada.
         * @pre \a plazas debe ser mayor o igual que las plazas ocupadas, o -1.
         */
        void establecerCupo(const string& asignatura, int plazas);

        /**
         * @brief Quita a un estudiante de las listas de espera de todas las asignaturas.
         * @param id ID del estudiante.
         * @post El estudiante no aparece en ninguna lista de espera.
         */
        void quitarDeTodasLasEsperas(int id);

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
         * @pre La asignatura debe estar registrada y tener al menos una plaza ocupada.
         * @post Si hay alguien en espera, se elimina de la lista y la plaza pasa
         * directamente a él (ocupadas no cambia). Si no, ocupadas disminuye en 1.
         * @return ID del estudiante promocionado, o -1 si no había nadie en espera.
         * @throws invalid_argument si no está registrada o no hay plazas ocupadas.
         */
        int liberarPlaza(const string& asignatura);

        /**
         * @brief Promociona al primero de la espera si hay plaza libre.
         *
         * Se usa tras ampliar el cupo: SistemaAvanzado la llama en bucle hasta
         * que devuelva -1, matriculando en la base a cada ID devuelto.
         * @param asignatura Nombre de la asignatura.
         * @pre La asignatura debe estar registrada.
         * @post Si había plaza y alguien esperando, sale de la lista y ocupadas
         * aumenta en 1.
         * @return ID del estudiante promocionado, o -1 si no se promocionó a nadie.
         * @throws invalid_argument si la asignatura no está registrada.
         */
        int promocionar(const string& asignatura);



        /**
         * @brief Coprueba si la asignatura ya esta registrada.
         * @param asignatura Nombre de la asignatura.
         * @return true si esta registrada, false en caso contrario.
         */
        bool estaRegistrada(const string& asignatura) const;

        /**
         * @brief Comprueba si un estudiante está en la lista de espera de una asignatura.
         * @param id ID del estudiante.
         * @param asignatura Nombre de la asignatura.
         * @pre La asignatura debe estar registrada.
         * @return true si el estudiante está en la espera, false en caso contrario.
         * @throws invalid_argument si la asignatura no está registrada.
         */
        bool estaEnEspera(int id, const string& asignatura) const;

        /**
         * @brief Comprueba si una asignatura tiene alguna plaza libre.
         * @param asignatura Nombre de la asignatura.
         * @pre la asignatura debe estar registrada
         * @return true si hay plaza disponible, false en caso contrario.
         * @throws invalid_argument Si la asignatura no está registrada en el gestor de cupos.
         */
        bool hayPlaza(const string& asignatura) const;


        /**
         * @brief Quita a un estudiante de la lista de espera de una asignatura.
         * @param id ID del estudiante.
         * @param asignatura Nombre de la asignatura.
         * @pre La asignatura debe estar registrada.
         * @post El estudiante deja de estar en la espera de esa asignatura.
         * @return true si estaba en la espera, false si no.
         * @throws invalid_argument si la asignatura no está registrada.
         */
        bool quitarDeEspera(int id, const string& asignatura);

        /**
         * @brief Muestra la lista de espera de una asignatura, en orden de llegada.
         * @param asignatura Nombre de la asignatura.
         * @param os Flujo de salida.
         * @pre La asignatura debe estar registrada.
         * @post 
         */
        void listarEspera(const string& asignatura, ostream& os) const;
      
};

#endif // GESTOR_CUPOS_H