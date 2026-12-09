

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

        Estudiante getEstudiante(int id) const;

        Asignatura getAsignatura(const string& nombre) const;

        set<Estudiante> getEstudiantesPorAsignatura(const string& asignatura) const;

        set<Asignatura> getAsignaturasPorEstudiante(int id) const;

        bool existeEstudiante(int id) const;

        bool existeAsignatura(const string& nombre) const;

        void aniadirEstudiante(int id, const string& nombre);

        void aniadirAsignatura(const string& nombre);

        void borrarEstudiante(int id);

        void borrarAsignatura(const string& nombre);

        void modificarEstudiante(int id, const string& nuevoNombre);

        void modificarAsignatura(const string& nombre, const string& nuevoNombre);

        int numeroDeEstudiantes() const;

        int numeroDeAsignaturas() const;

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
    

        operador menor (<) para Estudiante y Asignatura
        sobrecarga del operador de inserción (<<) para Estudiante y Asignatura

        */
        
};

#endif