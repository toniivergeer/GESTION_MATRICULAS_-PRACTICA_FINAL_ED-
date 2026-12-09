
#include "sistema_matriculas.h"

#include <map>
#include <set>
#include <string>

using namespace std;

/* =========================
 Sistema de Matrículas
 ========================= */


/* ----- Consultas ----- */

Estudiante SistemaMatriculas::getEstudiante(int id) const{
    return estudiantes.at(id);
}



Asignatura SistemaMatriculas::getAsignatura(const string& nombre) const{
    return asignaturas.at(nombre);
}



set<Estudiante> SistemaMatriculas::getEstudiantesPorAsignatura(const string& asignatura) const{
    set<Estudiante> resultado;

    if(existeAsignatura(asignatura)){
        for(int id : matriculas.at(asignatura)){
            resultado.altaEstudiante(estudiantes.at(id));
        }
    }
    return resultado;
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
    
    if(existeAsignatura(asignatura)){
        
        return matriculas.at(asignatura).find(id) != matriculas.at(asignatura).end();
    }
    return false;
}



void SistemaMatriculas::altaEstudiante(int id, const string& nombre){
    estudiantes.insert({id, Estudiante(id, nombre)});
}



void SistemaMatriculas::crearAsignatura(const string& nombre){
    asignaturas.insert(nombre);
    matriculas.insert({nombre, set<int>()}); // Creamos una entrada para esa asignatura en matrículas, con un set de IDs vacío.
}



void SistemaMatriculas::matricularEstudiante(int id, const string& asignatura){
    if(existeEstudiante(id) && existeAsignatura(asignatura)){
        matriculas.at(asignatura).insert(id);
    }
}



void SistemaMatriculas::desmatricularEstudiante(int id, const string& asignatura){
    if(existeEstudiante(id) && existeAsignatura(asignatura)){
        matriculas.at(asignatura).erase(id);
    }
}



void SistemaMatriculas::bajaEstudiante(int id){
    
    if(existeEstudiante(id)){

        // Primero borramos al estudiante de todas las asignaturas en las que está matriculado
        borrarMatriculasEstudiante(id);

        // Finalmente, borramos al estudiante del sistema
        estudiantes.erase(id);
    }
    
}



void SistemaMatriculas::eliminarAsignatura(const string& nombre){
    
    if(existeAsignatura(nombre)){
        // Eliminamos todas las matrículas de esa asignatura y luego eliminamos la asignatura del sistema
        borrarMatriculasAsignatura(nombre); 
        asignaturas.erase(nombre);
        
    }
}



void SistemaMatriculas::borrarMatriculasEstudiante(int id){
    for(auto& pair : matriculas){
        desmatricularEstudiante(id, pair.first);
    }
}



void SistemaMatriculas::borrarMatriculasAsignatura(const string& nombre){
    matriculas.erase(nombre);
}



void SistemaMatriculas::modificarEstudiante(int id, const string& nuevoNombre){
    if(existeEstudiante(id)){
        estudiantes.at(id) = Estudiante(id, nuevoNombre);
    }
}



void SistemaMatriculas::modificarAsignatura(const string& nombre, const string& nuevoNombre){
    if(existeAsignatura(nombre)){
        // Primero, obtenemos el conjunto de IDs de estudiantes matriculados en la asignatura antigua
        set<int> estudiantesDeAsignatura = matriculas.at(nombre);

        eliminarAsignatura(nombre);
        crearAsignatura(nuevoNombre);

        // Matriculamos a los estudiantes en la nueva asignatura
        for(int id : estudiantesMatriculados){
            matricularEstudiante(id, nuevoNombre);
        }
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
        os << "Listado de Estudiiantes matriculados en " << asignatura << ":\n";

        for(const auto& id : matriculas.at(asignatura)){
            os <<estudiantes.at(id) << "\n";
        }
    }

}


