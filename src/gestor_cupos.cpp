/**
 * @file gestor_cupos.cpp
 * @brief Implementación de la clase GestorCupos.
 * 
 * @author Fernando Molina Ríos, Jose Luis Martín García, Toni Verger Vallespir
 * @date 10/12/2026
 */

#include "gestor_cupos.h"

#include <algorithm>
#include <stdexcept>

using namespace std;


bool GestorCupos::estaRegistrada(const string& asignatura) const{
    return cupos.find(asignatura) != cupos.end();
}



void GestorCupos::invalidNoRegistrada(const string& asignatura) const{
    if(!estaRegistrada(asignatura))
        throw invalid_argument("ERROR. La asignatura debe estar registrada");
}



void GestorCupos::invalidYaRegistrada(const string& asignatura) const{
    if(estaRegistrada(asignatura)){
        throw invalid_argument("ERROR. La asignatura ya esta regstrada.");
    }
}

void GestorCupos::invalidNumPlazas(int plazas) const{
    if(plazas < -1){
        throw invalid_argument("ERROR. El numero de plazas no es valido.");
    }
}



InfoCupo& GestorCupos::obtener(const string& asignatura){
    invalidNoRegistrada(asignatura);

    return cupos.find(asignatura)->second;
}


const InfoCupo& GestorCupos::obtener(const string& asignatura) const{
    invalidNoRegistrada(asignatura);

    return cupos.find(asignatura)->second;
}



list<int>::iterator GestorCupos::buscarEnEspera(int id, InfoCupo& info){
    return find(info.estudiantesEnEspera.begin(), info.estudiantesEnEspera.end(), id);
}



list<int>::const_iterator GestorCupos::buscarEnEspera(int id, const InfoCupo& info) const{
    return find(info.estudiantesEnEspera.begin(), info.estudiantesEnEspera.end(), id);
}

void GestorCupos::vaciarAsignatura(const string& nombre) {

    InfoCupo& info = obtener(nombre);

    info.ocupadas = 0;
    info.estudiantesEnEspera.clear();
}

int GestorCupos::extraerPrimeroEspera(InfoCupo& info) {
    if (info.estudiantesEnEspera.empty()) {
        return -1;
    }

    int id = info.estudiantesEnEspera.front();
    info.estudiantesEnEspera.pop_front();

    return id;
}


void GestorCupos::registrarAsignatura(const string& asignatura, int plazas){
    invalidYaRegistrada(asignatura);
    invalidNumPlazas(plazas);

    cupos.insert({asignatura,InfoCupo(plazas)});
}



void GestorCupos::establecerCupo(const string& asignatura, int plazas){
    InfoCupo& info = obtener(asignatura);

    invalidNumPlazas(plazas);

    if(plazas != -1 && plazas < info.ocupadas){
        throw invalid_argument("El cupo no es valido.");
    }

    info.plazas = plazas;
}

bool GestorCupos::hayPlaza(const InfoCupo& info) const{
    return info.plazas == -1 || info.ocupadas < info.plazas;
}


bool GestorCupos::hayPlaza(const string& asignatura) const{
    const InfoCupo& info = obtener(asignatura);

    return hayPlaza(info);
}



ResultadoOcupar GestorCupos::intentarOcupar(int id, const string& asignatura) {
    InfoCupo& info = obtener(asignatura);

    if (buscarEnEspera(id, info) != info.estudiantesEnEspera.end()) {
        return ResultadoOcupar::YA_EN_ESPERA;
    }

    if (hayPlaza(info)) {
        info.ocupadas++;
        return ResultadoOcupar::MATRICULADO;
    }

    info.estudiantesEnEspera.push_back(id);
    return ResultadoOcupar::EN_ESPERA;
}



int GestorCupos::liberarPlaza(const string& asignatura){
    InfoCupo& info = obtener(asignatura);

    if(info.ocupadas == 0){
        throw invalid_argument("La asignatura notiene plazas ocupadas que liberar.");
    }

    if(!info.estudiantesEnEspera.empty()){
        return extraerPrimeroEspera(info);
    }
    else{
        info.ocupadas--;
        return -1;
    }

}



int GestorCupos::promocionar(const string& asignatura){
    InfoCupo& info = obtener(asignatura);

    if(!hayPlaza(info) || info.estudiantesEnEspera.empty()){
        return -1;
    }

    int promocionado = extraerPrimeroEspera(info);
    info.ocupadas++;

    return promocionado;
}



bool GestorCupos::estaEnEspera(int id, const string& asignatura) const{
    const InfoCupo& info = obtener(asignatura);

    return buscarEnEspera(id,info) != info.estudiantesEnEspera.end();
}



bool GestorCupos::quitarDeEspera(int id, const string& asignatura) {
    InfoCupo& info = obtener(asignatura);

    auto it = buscarEnEspera(id, info);

    if (it == info.estudiantesEnEspera.end()) {
        return false;
    }

    info.estudiantesEnEspera.erase(it);
    return true;
}



void GestorCupos::quitarDeTodasLasEsperas(int id){
    for(auto& par : cupos){
        par.second.estudiantesEnEspera.remove(id);
    }
}



void GestorCupos::listarEspera(const string& asignatura, ostream& os) const {
    const InfoCupo& info = obtener(asignatura);

    os << "Lista de espera de " << asignatura << "\n";

    if (info.estudiantesEnEspera.empty()) {
        os << "     (nadie en espera)... \n";
    }
    else {
        int posicion = 1;

        for (int id : info.estudiantesEnEspera) {
            os << "     " << posicion << ". Estudiante: " << id << "\n";
            posicion++;
        }
    }
}



void GestorCupos::renombrarAsignatura(const string& antiguo, const string& nuevo) {
    if (antiguo == nuevo) {
        throw invalid_argument("El nombre nuevo debe ser distinto al antiguo.");
    }

    invalidNoRegistrada(antiguo);

    invalidYaRegistrada(nuevo);

    InfoCupo info = obtener(antiguo);

    cupos.erase(antiguo);
    cupos.insert({nuevo, info});
}



void GestorCupos::eliminarAsignatura(const string& asignatura){
    obtener(asignatura); //comprobar que existe.
    cupos.erase(asignatura);
}
