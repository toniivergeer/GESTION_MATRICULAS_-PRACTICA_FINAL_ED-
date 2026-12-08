

#ifndef SISTEMA_MATRICULAS_H
#define SISTEMA_MATRICULAS_H

#include "estudiante.h"
#include "asignatura.h"

#include <map>
#include <set>
#include <string>

using namespace std;

/* =========================
 Sistema de Matrículas
 ========================= */

class SistemaMatriculas {
    private:
        map<int, Estudiante> estudiantes; // ID -> Estudiante
        set<string> asignaturas; // Asignaturas únicas
        map<string, set<int>> matriculas; // Asignatura -> IDs estudiantes
    public:
        /* ----- Gestión de estudiantes ----- */
        void altaEstudiante(int id, const string& nombre);
        
        void bajaEstudiante(int id);

        /* ----- Gestión de asignaturas ----- */
        void crearAsignatura(const string& nombre);

        void eliminarAsignatura(const string& nombre);

        /* ----- Matrículas ----- */
        void matricular(int id, const string& asignatura);

        void desmatricular(int id, const string& asignatura);

        /* ----- Consultas ----- */
        void listarEstudiantes() const;

        void listarAsignaturas() const;

        void estudiantesPorAsignatura(const string& asignatura) const;

        /*
        getEstudiante()
        getAsignatura()
        getEstudiantesPorAsignatura()
        getAsignaturasPorEstudiante()
        existeEstudiante()
        existeAsignatura()
        AniadirEstudiante()
        AniadirAsignatura()
        borrarEstudiante()
        borrarAsignatura()
        modificarEstudiante()
        modificarAsignatura()
        numeroDeEstudiantes()
        numeroDeAsignaturas()
        listarEstudiantesOrdenados()
        listarAsignaturasOrdenadas()
    

        operador menor (<) para Estudiante y Asignatura
        sobrecarga del operador de inserción (<<) para Estudiante y Asignatura

        */
        
};

#endif