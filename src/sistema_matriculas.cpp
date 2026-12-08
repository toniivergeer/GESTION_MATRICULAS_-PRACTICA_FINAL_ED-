
#include "sistema_matriculas.h"

#include <map>
#include <set>
#include <string>

using namespace std;

/* =========================
 Sistema de Matrículas
 ========================= */


void SistemaMatriculas::altaEstudiante(int id, const string& nombre){
    estudiantes.insert({id, Estudiante(id, nombre)});
}

void SistemaMatriculas::bajaEstudiante(int id){
    estudiantes.erase(id);
    // Eliminar al estudiante de todas las asignaturas en las que estaba matriculado
}

/* ----- Gestión de asignaturas ----- */
void SistemaMatriculas::crearAsignatura(const string& nombre){
    asignaturas.insert(nombre);
}

void SistemaMatriculas::eliminarAsignatura(const string& nombre){
    asignaturas.erase(nombre);
    // Eliminar la asignatura de todas las matrículas

}

/* ----- Matrículas ----- */
void SistemaMatriculas::matricular(int id, const string& asignatura){
    
}

void SistemaMatriculas::desmatricular(int id, const string& asignatura){
    
}

/* ----- Consultas ----- */
void SistemaMatriculas::listarEstudiantes() const{

}

void SistemaMatriculas::listarAsignaturas() const{

}

void SistemaMatriculas::estudiantesPorAsignatura(const string& asignatura) const{

}
