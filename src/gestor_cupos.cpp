#include "sistema_matriculas.h"

#include <algorithm>
#include <stdexcept>

using namespace std;


pair<bool,string> GestorCupos::estaRegistrada(const string& asignatura){
    if(cupos.find(asignatura == cupos.end())){
        throw invalid_argument("ERROR. La asignatura debe estar registrada.");
    }
    else{
        return true;
    }
}
infoCupo& GestorCupos::obtener(const string& asignatura){
    estaRegistrada(asignatura);
    return cupos.find(asignatura)->second;
}


const infoCupo& GestorCupos::obtener(const string& asignatura) const{
    estaRegistrada(asignatura);
    return cupos.find(asignatura)->second;
}


void GestorCupos::registrarAsignatura(const string& asignatura, int plazas){
    estaRegistrada(asignatura);
    cupos.insert({asignatura,InfoCupo(plazas)});
}



void GestorCupos::establecerCupo(const string& asignatura, int plazas){

}

/**
 * @brief Comprueba si una asignatura tiene alguna plaza libre.
 * @param asignatura Nombre de la asignatura.
 * @pre la asignatura debe estar registrada
 * @return true si hay plaza disponible, false en caso contrario.
 * @throws invalid_argument Si la asignatura no está registrada en el gestor de cupos.
 */
bool GestorCupos::hayPlaza(const string& asignatura) const;

/**
 * @brief Intenta ocupar una plaza para un estudiante.
 * @param id ID del estudiante.
 * @param asignatura Nombre de la asignatura.
 * @pre la asignatura debe estar registrada
 * @pre El estudiante no debe estar ya matriculado en la asignatura.
 * @return MATRICULADO, EN_ESPERA o YA_EN_ESPERA ún el resultado.
 * @throws invalid_argument Si la asignatura no está registrada en el gestor de cupos.
 */
ResultadoOcupar GestorCupos::intentarOcupar(int id, const string& asignatura);

/**
 * @brief Libera una plaza de la asignatura y promociona al primero de la espera.
 * @param asignatura Nombre de la asignatura.
 * @pre La asignatura debe estar registrada y tener al menos una plaza ocupada.
 * @post Si hay alguien en espera, se elimina de la lista y la plaza pasa
 *       directamente a él (ocupadas no cambia). Si no, ocupadas disminuye en 1.
 * @return ID del estudiante promocionado, o -1 si no había nadie en espera.
 * @throws invalid_argument si no está registrada o no hay plazas ocupadas.
 */
int GestorCupos::liberarPlaza(const string& asignatura);

/**
 * @brief Promociona al primero de la espera si hay plaza libre.
 *
 * Se usa tras ampliar el cupo: SistemaAvanzado la llama en bucle hasta
 * que devuelva -1, matriculando en la base a cada ID devuelto.
 * @param asignatura Nombre de la asignatura.
 * @pre La asignatura debe estar registrada.
 * @post Si había plaza y alguien esperando, sale de la lista y ocupadas
 *       aumenta en 1.
 * @return ID del estudiante promocionado, o -1 si no se promocionó a nadie.
 * @throws invalid_argument si la asignatura no está registrada.
 */
int GestorCupos::promocionar(const string& asignatura);

/**
 * @brief Comprueba si un estudiante está en la lista de espera de una asignatura.
 * @param id ID del estudiante.
 * @param asignatura Nombre de la asignatura.
 * @pre La asignatura debe estar registrada.
 * @return true si el estudiante está en la espera, false en caso contrario.
 * @throws invalid_argument si la asignatura no está registrada.
 */
bool GestorCupos::estaEnEspera(int id, const string& asignatura) const;

/**
 * @brief Quita a un estudiante de la lista de espera de una asignatura.
 * @param id ID del estudiante.
 * @param asignatura Nombre de la asignatura.
 * @pre La asignatura debe estar registrada.
 * @post El estudiante deja de estar en la espera de esa asignatura.
 * @return true si estaba en la espera, false si no.
 * @throws invalid_argument si la asignatura no está registrada.
 */
bool GestorCupos::quitarDeEspera(int id, const string& asignatura);

/**
 * @brief Quita a un estudiante de las listas de espera de todas las asignaturas.
 * @param id ID del estudiante.
 * @post El estudiante no aparece en ninguna lista de espera.
 */
void GestorCupos::quitarDeTodasLasEsperas(int id);

/**
 * @brief Muestra la lista de espera de una asignatura, en orden de llegada.
 * @param asignatura Nombre de la asignatura.
 * @param os Flujo de salida.
 * @pre La asignatura debe estar registrada.
 * @post 
 */
void GestorCupos::listarEspera(const string& asignatura, ostream& os) const;

/**
 * @brief Cambia el nombre de una asignatura conservando su cupo y su espera.
 * @param antiguo Nombre actual.
 * @param nuevo Nombre nuevo.
 * @pre Los parámetros deben ser distintos, y antiguo debe estar registrado y nuevo no.
 * @post La información de cupo pasa a la clave nuevo.
 * @throws invalid_argument si no se cumplen las precondiciones.
 */
void GestorCupos::renombrarAsignatura(const string& antiguo, const string& nuevo);

/**
 * @brief Elimina una asignatura del gestor junto con su lista de espera.
 * @param asignatura Nombre de la asignatura.
 * @pre La asignatura debe estar registrada.
 * @post La asignatura y su lista de espera desaparecen.
 * @throws invalid_argument si la asignatura no está registrada.
 */
void GestorCupos::eliminarAsignatura(const string& asignatura);
