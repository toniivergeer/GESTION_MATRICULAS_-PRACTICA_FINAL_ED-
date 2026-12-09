
#include "sistema_matriculas.h"

#include <map>
#include <set>
#include <string>

using namespace std;

/* =========================
 Sistema de Matrículas
 ========================= */


void SistemaMatriculas::altaEstudiante(int id, const string& nombre);
        
void SistemaMatriculas::bajaEstudiante(int id);

/* ----- Gestión de asignaturas ----- */
void SistemaMatriculas::crearAsignatura(const string& nombre);

void SistemaMatriculas::eliminarAsignatura(const string& nombre);

/* ----- Matrículas ----- */
void SistemaMatriculas::matricular(int id, const string& asignatura);

void SistemaMatriculas::desmatricular(int id, const string& asignatura);

/* ----- Consultas ----- */

Estudiante SistemaMatriculas::getEstudiante(int id) const{
    return estudiantes.at(id);
}

Asignatura SistemaMatriculas::getAsignatura(const string& nombre) const{
    return asignaturas.at(nombre);
}

set<Estudiante> SistemaMatriculas::getEstudiantesPorAsignatura(const string& asignatura) const{

}

set<Asignatura> SistemaMatriculas::getAsignaturasPorEstudiante(int id) const;

bool SistemaMatriculas::existeEstudiante(int id) const{
    
    return estudiantes.find(id) != estudiantes.end();
}

bool SistemaMatriculas::existeAsignatura(const string& nombre) const{
    
    return asignaturas.find(nombre) != asignaturas.end();
}

bool existeMatricula(int id, const string& asignatura) const{
    
    if(existeAsignatura(asignatura)){
        
        return matriculas.at(asignatura).find(id) != matriculas.at(asignatura).end();
    }
    return false;
}

void SistemaMatriculas::aniadirEstudiante(int id, const string& nombre){
    estudiantes.insert({id, Estudiante(id, nombre)});
}

void SistemaMatriculas::aniadirAsignatura(const string& nombre){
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

void SistemaMatriculas::borrarEstudiante(int id){
    
    if(existeEstudiante(id)){

        // Primero borramos al estudiante de todas las asignaturas en las que está matriculado
        borrarMatriculasEstudiante(id);

        // Finalmente, borramos al estudiante del sistema
        estudiantes.erase(id);
    }
    
}

void SistemaMatriculas::borrarAsignatura(const string& nombre){
    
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

void SistemaMatriculas::modificarEstudiante(int id, const string& nuevoNombre);

void SistemaMatriculas::modificarAsignatura(const string& nombre, const string& nuevoNombre);

int SistemaMatriculas::numeroDeEstudiantes() const;

int SistemaMatriculas::numeroDeAsignaturas() const;

void SistemaMatriculas::listarEstudiantes() const;

void SistemaMatriculas::listarAsignaturas() const;

void SistemaMatriculas::listarEstudiantesPorAsignatura(const string& asignatura) const;
