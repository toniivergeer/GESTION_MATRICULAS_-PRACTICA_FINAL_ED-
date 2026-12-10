/**
 * @file sistema_matriculas.cpp
 * @brief Implementación de la clase SistemaMatriculas.
 * 
 * @author Fernando Molina Ríos, Jose Luis Martín García, Toni Verger Vallespir
 * @date 10/12/2026
 */

#include "sistema_matriculas.h"

#include <map>
#include <set>
#include <string>
#include <stdexcept>

using namespace std;

/* =========================
 Sistema de Matrículas
 ========================= */


/* ----- Consultas ----- */

Estudiante SistemaMatriculas::getEstudiante(int id) const{
    if(existeEstudiante(id)){
        return estudiantes.at(id);
    }else{
        throw invalid_argument("El estudiante no existe");
    }
}
    


Asignatura SistemaMatriculas::getAsignatura(const string& nombre) const{
    if(existeAsignatura(nombre)){
        return Asignatura(nombre);
    }else{
        throw invalid_argument("La asignatura no existe");
    }
}



set<Estudiante> SistemaMatriculas::getEstudiantesPorAsignatura(const string& asignatura) const{
    set<Estudiante> resultado;

    if(existeAsignatura(asignatura)){
        for(int id : matriculas.at(asignatura)){
            resultado.insert(estudiantes.at(id));
        }
    }

    if(!resultado.empty()){
        return resultado;

    }else{
        throw invalid_argument("No hay estudiantes matriculados en la asignatura");

    }
}



set<Asignatura> SistemaMatriculas::getAsignaturasPorEstudiante(int id) const{
    set<Asignatura> resultado;

    if(existeEstudiante(id)){
        for(const auto& pair : matriculas){
            if(pair.second.find(id) != pair.second.end()){
                resultado.insert(Asignatura(pair.first));
            }
        }
    }
    return resultado;
}



bool SistemaMatriculas::existeEstudiante(int id) const{
    
    return estudiantes.find(id) != estudiantes.end();
}



bool SistemaMatriculas::existeAsignatura(const string& nombre) const{
    
    return asignaturas.find(nombre) != asignaturas.end();
}



bool SistemaMatriculas::existeMatricula(int id, const string& asignatura) const{
    
    if(existeEstudiante(id) && existeAsignatura(asignatura)){
        
        return matriculas.at(asignatura).find(id) != matriculas.at(asignatura).end();
    } else{
        throw invalid_argument("El estudiante o la asignatura no existen");
    }
    return false;
}



void SistemaMatriculas::altaEstudiante(int id, const string& nombre){
    if(existeEstudiante(id)){
        throw invalid_argument("El estudiante ya existe");
    }else{    
        estudiantes.insert({id, Estudiante(id, nombre)});
    }
}



void SistemaMatriculas::crearAsignatura(const string& nombre, int plazas){

    if(existeAsignatura(nombre)){
        throw invalid_argument("La asignatura ya existe");
    }

    cupos.registrarAsignatura(nombre,plazas);

    asignaturas.insert(nombre);
    matriculas.insert({nombre, set<int>()}); // Creamos una entrada para esa asignatura en matrículas, con un set de IDs vacío.

}


ResultadoMatricula SistemaMatriculas::matricularEstudiante(int id, const string& asignatura){
    if(!existeEstudiante(id) || !existeAsignatura(asignatura)){
        throw invalid_argument("El estudiante o la asignatura no existen");
        
    }
    
    if(existeMatricula(id, asignatura)){ //si ya existe la matrícula, ya salimos directamente.
        return ResultadoMatricula::YA_MATRICULADO;
    }

    ResultadoOcupar resultado = cupos.intentarOcupar(id, asignatura);
    

    switch(resultado){
        case ResultadoOcupar::MATRICULADO:
            matriculas.at(asignatura).insert(id);
            return ResultadoMatricula::MATRICULADO;
            break;

        case ResultadoOcupar::EN_ESPERA:
            return ResultadoMatricula::EN_ESPERA;
            break;
        
        case ResultadoOcupar::YA_EN_ESPERA:
            return ResultadoMatricula::YA_EN_ESPERA;
            break;

        default:
            throw invalid_argument("ERROR. Resultado de Ocupacion no valido.");
            break;
    }


}



void SistemaMatriculas::desmatricularEstudiante(int id, const string& asignatura){
    if(!existeEstudiante(id) || !existeAsignatura(asignatura)){
        throw invalid_argument("El estudiante o la asignatura no existen");
    }

    auto& lista = matriculas.at(asignatura);
    auto it = lista.find(id);

    // Comprobamos si está matriculado (entonces liberamos su plaza).
    if(it != lista.end()){
        // liberarPlaza devuelve el ID del primer estudiante en espera (si hay).
        int promocionado = cupos.liberarPlaza(asignatura);
        // quitamos al estudiante que se marcha de matriculas.
        lista.erase(it);

        // si ya estaba esperando alguien, ocupa la plaza que se ha liberado.
        if(promocionado != -1){
            lista.insert(promocionado);
        }
    }
    // si no está matriculado, lo intentamos quitar de la lista de espera.
    else{
        cupos.quitarDeEspera(id, asignatura);
    }


}



void SistemaMatriculas::bajaEstudiante(int id){
    
    if(existeEstudiante(id)){

        // Primero borramos al estudiante de todas las asignaturas en las que está matriculado
        borrarMatriculasEstudiante(id);

        // Finalmente, borramos al estudiante del sistema
        estudiantes.erase(id);
    } else{
        throw invalid_argument("El estudiante no existe");
    }
    
}



void SistemaMatriculas::eliminarAsignatura(const string& nombre){
    
    if(!existeAsignatura(nombre)){
        throw invalid_argument("La asignatura no existe");
    }
    // Eliminamos todas las matrículas de esa asignatura y luego eliminamos la asignatura del sistema
    borrarMatriculasAsignatura(nombre);
    
    cupos.eliminarAsignatura(nombre);   // eliminamos la asignatura de gestor_cupos.
    asignaturas.erase(nombre);          // eliminamos la asignatura de asignaturas.
    matriculas.erase(nombre);           // eliminamos la asignatura de matriculas.
    
}



void SistemaMatriculas::borrarMatriculasEstudiante(int id){
    if(!existeEstudiante(id)){
        throw invalid_argument("El estudiante no existe");
    }

    for(const auto& par : matriculas){
        desmatricularEstudiante(id, par.first);
    }
}



void SistemaMatriculas::borrarMatriculasAsignatura(const string& nombre){
    if(!existeAsignatura(nombre)){
        throw invalid_argument("La asignatura no existe");
    }
    matriculas.at(nombre).clear();
    cupos.vaciarAsignatura(nombre);
}



void SistemaMatriculas::modificarEstudiante(int id, const string& nuevoNombre){
    if(existeEstudiante(id)){
        estudiantes.at(id) = Estudiante(id, nuevoNombre);
    } else{
        throw invalid_argument("El estudiante no existe");
    }
}



void SistemaMatriculas::modificarAsignatura(const string& nombre, const string& nuevoNombre){
    
    // Comprobamos previamente que exista la asignatura a modificar.
    if(!existeAsignatura(nombre)){
        throw invalid_argument("La asignatura original no existe");
    }
    
    if(nombre == nuevoNombre){
        throw invalid_argument("El nombre de la asignatura original y el nuevo no pueden ser el mismo");
    }
    // Comprobamos que la nueva asignatura no exista ya en el sistema.
    if(existeAsignatura(nuevoNombre)){
        throw invalid_argument("La nueva asignatura ya existe");
    }


    // Renombramos la asignatura en GestorCupos.
    cupos.renombrarAsignatura(nombre, nuevoNombre);

    // Eliminamos el antiguo y creamos el nuevo.
    asignaturas.erase(nombre);
    asignaturas.insert(nuevoNombre);

    //Movemos las matrículas al nuevo.
    matriculas.insert({nuevoNombre, matriculas.at(nombre)});
    matriculas.erase(nombre);

}


int SistemaMatriculas::numeroDeEstudiantes() const{
    return estudiantes.size();
}



int SistemaMatriculas::numeroDeAsignaturas() const{
    return asignaturas.size();
}

void SistemaMatriculas::establecerCupo(const string& nombre, int plazas){

    cupos.establecerCupo(nombre, plazas);

    int id = cupos.promocionar(nombre);

    while(id != -1){
        matriculas.at(nombre).insert(id);
        id = cupos.promocionar(nombre);
    }
}

void SistemaMatriculas::listarEstudiantes(ostream& os) const{
    
    os << "Listado de Estudiantes:\n";

    for(const auto& e : estudiantes){
        os << e.second << "\n";
    }

}



void SistemaMatriculas::listarAsignaturas(ostream& os) const{
    
    os << "Listado de Asignaturas:\n";

    for(const auto& a : asignaturas){
        os << a << "\n";
    }

}



void SistemaMatriculas::listarEstudiantesPorAsignatura(const string& asignatura, ostream& os) const{

    if(!existeAsignatura(asignatura)){
        os << "La asignatura " << asignatura << " no existe en el sistema.\n";
    }else
    {       
        os << "Listado de Estudiantes matriculados en " << asignatura << ":\n";

        for(const auto& id : matriculas.at(asignatura)){
            os <<estudiantes.at(id) << "\n";
        }
    }

}

void SistemaMatriculas::listarEspera(const string& nombre, ostream& os) const{

    cupos.listarEspera(nombre, os);
}


