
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



void SistemaMatriculas::crearAsignatura(const string& nombre){

    if(existeAsignatura(nombre)){
        throw invalid_argument("La asignatura ya existe");
    }else{
        asignaturas.insert(nombre);
        matriculas.insert({nombre, set<int>()}); // Creamos una entrada para esa asignatura en matrículas, con un set de IDs vacío.
    }
}


void SistemaMatriculas::matricularEstudiante(int id, const string& asignatura){
    if(existeEstudiante(id) && existeAsignatura(asignatura)){
        matriculas.at(asignatura).insert(id);
    } else{
        throw invalid_argument("El estudiante o la asignatura no existen");
    }
}



void SistemaMatriculas::desmatricularEstudiante(int id, const string& asignatura){
    if(existeEstudiante(id) && existeAsignatura(asignatura)){
        matriculas.at(asignatura).erase(id);
    } else{
        throw invalid_argument("El estudiante o la asignatura no existen");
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
    
    if(existeAsignatura(nombre)){
        // Eliminamos todas las matrículas de esa asignatura y luego eliminamos la asignatura del sistema
        borrarMatriculasAsignatura(nombre); 
        asignaturas.erase(nombre);
        
    } else{
        throw invalid_argument("La asignatura no existe");
    }
}



void SistemaMatriculas::borrarMatriculasEstudiante(int id){
    if(!existeEstudiante(id)){
        throw invalid_argument("El estudiante no existe");
    }

    for(auto& pair : matriculas){
        desmatricularEstudiante(id, pair.first);
    }
}



void SistemaMatriculas::borrarMatriculasAsignatura(const string& nombre){
    if(!existeAsignatura(nombre)){
        throw invalid_argument("La asignatura no existe");
    }
    matriculas.erase(nombre);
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
        throw invalid_argument("La asignatura no existe");
    }
    
    if(nombre == nuevoNombre){
        throw invalid_argument("El nombre de la asignatura no puede ser el mismo");
    }
    // Comprobamos que la nueva asignatura no exista ya en el sistema.
    if(existeAsignatura(nuevoNombre)){
        throw invalid_argument("La nueva asignatura ya existe");
    }


    // 1. Obtener el conjunto de IDs de estudiantes matriculados en la asignatura antigua
    set<int> estudiantesDeAsignatura = matriculas.at(nombre);

    // 2. Eliminar la asignatura con el nombre antiguo y crear la nueva
    eliminarAsignatura(nombre);
    crearAsignatura(nuevoNombre);

    // 3. Matriculamos a los estudiantes en la nueva asignatura
    for(int id : estudiantesDeAsignatura){
        matricularEstudiante(id, nuevoNombre);
    }
}




int SistemaMatriculas::numeroDeEstudiantes() const{
    return estudiantes.size();
}



int SistemaMatriculas::numeroDeAsignaturas() const{
    return asignaturas.size();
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


