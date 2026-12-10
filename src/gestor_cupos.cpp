#include "sistema_matriculas.h"

#include <algorithm>
#include <stdexcept>

using namespace std;


bool GestorCupos::estaRegistrada(const string& asignatura){
    if(cupos.find(asignatura) == cupos.end()){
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
    InfoCupo& info = obtener(asignatura);

    if(plazas != -1 && plazas < info.ocupadas){
        throw invalid_argument("El cupo no puede ser menos que las plazas ocupadas");
    }

    info.plazas = plazas;
}



bool GestorCupos::hayPlaza(const string& asignatura) const{
    const InfoCupo& info = obtener(asignatura);

    return info.plazas == -1 || info.ocupadas < info.plazas;
}



ResultadoOcupar GestorCupos::intentarOcupar(int id, const string& asignatura){
    infoCupo& info = obtener(asignatura);

    // Si ya espera, no se vuelve a añadir:
    if(find(info.espera.begin(), info.espera.end(), id) != info.espera.end()){
        return ResultadoOcupar::YA_EN_ESPERA;
    }

    if(hayPlaza(asignatura)){
        info.ocupadas++;
        return ResultadoOcupar::MATRICULADO;
    }

    info.espera.push_back(id);
    return ResultadoOcupar::EN_ESPERA;
}



int GestorCupos::liberarPlaza(const string& asignatura){
    infoCupo& info = obtener(asignatura);

    if(info.ocupadas == 0){
        throw invalid_argument("La asignatura notiene plazas ocupadas que liberar.");
    }

    if(!info.espera.empty()){
        int promocionado = info.espera.front();
        info.espera.pop_front();

        return promocionado;
    }
    else{
        info.ocupadas--;
        return -1;
    }

}



int GestorCupos::promocionar(const string& asignatura){
    infoCupo& info = obtener(asignatura);

    if(hayPlaza(asignatura) && !info.espera.empty()){
        int promocionad = info.espera.front();
        info.espera.pop_fornt();
        info.ocupadas++;

        return promocionado;
    }
    else{
        return -1;
    }
}



bool GestorCupos::estaEnEspera(int id, const string& asignatura) const{
    const InfoCupo& info = obtener(asignatura);

    return find(info.espera.begin(), info.espera.end(), id) != info.espera.end();
}



bool GestorCupos::quitarDeEspera(int id, const string& asignatura){

    auto it = find(info.espera.begin(), info.espera.end(), id);
    if(it == info.espera.end()){
        return false;
    }

    info.espera.erase(it);
    return true;
}



void GestorCupos::quitarDeTodasLasEsperas(int id){
    for(auto& par : cupos){
        par.second.espera.remove(id);
    }
}



void GestorCupos::listarEspera(const string& asignatura, ostream& os) const{
    os << "Lista de espera de " << asignatura << "\n";

    if(info.espera.empty()){
        os << "     (nadie en espera)... \n";
        
    }
    else{
        int posicion = 1;
        for(int id : info.espera){
            os << "     " << posicion << ". Estudiante: " << id << "\n";
            posicion++;
        }
    }
}



void GestorCupos::renombrarAsignatura(const string& antiguo, const string& nuevo){
    if(antiguo == nuevo){
        throw invalid_argument("El nombre nuevo debe ser distinto al antiguo.");
    }

    if(cupos.find(nuevo) != cupos.end()){
        throw invalid_argument("La asignatura nueva ya esta registrada");
    }
    
    InfoCupo info = obtener(asignatura); // copia (lanza si no existe).

    cupos.erase(antiguo);
    cupos.insert({nuevo, info});
}



void GestorCupos::eliminarAsignatura(const string& asignatura){
    obtener(asignatura); //comprobar que existe.
    cupos.erase(asignatura);
}
