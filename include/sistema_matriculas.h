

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
        // Estos atributos almacenan la información de los estudiantes, asignaturas y matrículas.
        // Dada sus tipos de valores, no es necesario implementar sobrecargas de operadores de comparación, 
        // ya que los tipos de datos utilizados (int y string) ya tienen implementadas las comparaciones necesarias.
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

        /**
         * @brief Obtiene un estudiante por su ID.
         * @param id El ID del estudiante.
         * @return El objeto Estudiante correspondiente al ID proporcionado.
         */
        Estudiante getEstudiante(int id) const;

        /**
         * @brief Obtiene una asignatura por su nombre.
         * @param nombre El nombre de la asignatura.
         * @return El objeto Asignatura correspondiente al nombre proporcionado.
         */
        Asignatura getAsignatura(const string& nombre) const;

        /**
         * @brief Obtiene todos los estudiantes matriculados en una asignatura específica.
         * @param asignatura El nombre de la asignatura.
         * @return Un conjunto SET con los estudiantes matriculados en la asignatura.
         */
        set<Estudiante> getEstudiantesPorAsignatura(const string& asignatura) const;

        /**
         * @brief Obtiene todas las asignaturas en las que un estudiante específico está matriculado.
         * @param id El ID del estudiante.
         * @return Un conjunto SET con las asignaturas en las que el estudiante está matriculado.
         */
        set<Asignatura> getAsignaturasPorEstudiante(int id) const;

        /**
         * @brief Comprueba si un estudiante existe en el sistema por su ID.
         * @param id El ID del estudiante.
         * @return true si el estudiante existe, false en caso contrario.
         */
        bool existeEstudiante(int id) const;

        /**
         * @brief Comprueba si una asignatura existe en el sistema por su nombre.
         * @param nombre El nombre de la asignatura.
         * @return true si la asignatura existe, false en caso contrario.
         */
        bool existeAsignatura(const string& nombre) const;

        /**
         * @brief Comprueba si una matrícula existe en el sistema (si un estudiante está matriculado en una asignatura específica).
         * @param id El ID del estudiante.
         * @param asignatura El nombre de la asignatura.
         * @return true si la matrícula existe, false en caso contrario.
         */
        bool existeMatricula(int id, const string& asignatura) const;

        /**
         * @brief Añade un nuevo estudiante al sistema.
         * @param id El ID del estudiante a añadir.
         * @param nombre El nombre del estudiante.
         */
        void aniadirEstudiante(int id, const string& nombre);

        /**
         * @brief Añade una nueva asignatura al sistema.
         * @param nombre El nombre de la asignatura a añadir.
         */
        void aniadirAsignatura(const string& nombre);
    
        /**
         * @brief Matricula un estudiante en una asignatura.
         * @param id El ID del estudiante a matricular.
         * @param asignatura El nombre de la asignatura.
         */
        void matricularEstudiante(int id, const string& asignatura);
    
        /**
         * @brief Desmatricula un estudiante de una asignatura.
         * @param id El ID del estudiante a desmatricular.
         * @param asignatura El nombre de la asignatura.
         */
        void desmatricularEstudiante(int id, const string& asignatura);

        /**
         * @brief Borra un estudiante del sistema, junto con todas sus matrículas.
         * @param id El ID del estudiante a borrar.
         */
        void borrarEstudiante(int id);

        /**
         * @brief Borra una asignatura del sistema, junto con todas las matrículas asociadas.
         * @param nombre El nombre de la asignatura a borrar.
         */
        void borrarAsignatura(const string& nombre);

        /**
         * @brief Borra todas las matrículas de un estudiante específico.
         * @param id El ID del estudiante al que se le borrarán las matrículas.
         */
        void borrarMatriculasEstudiante(int id);

        /**
         * @brief Borra todas las matrículas de una asignatura específica.
         * @param nombre El nombre de la asignatura de la que se borrarán las matrículas.
         */
        void borrarMatriculasAsignatura(const string& nombre);

        /**
         * @brief Modifica el nombre de un estudiante existente.
         * @param id El ID del estudiante a modificar.
         * @param nuevoNombre El nuevo nombre del estudiante.
         * @post El nombre del estudiante con el \a id especificado será actualizado a \a nuevoNombre.
         */
        void modificarEstudiante(int id, const string& nuevoNombre);
    
        /**
         * @brief Modifica el nombre de una asignatura existente.
         * @param nombre El nombre de la asignatura a modificar.
         * @param nuevoNombre El nuevo nombre de la asignatura.
         * @post El nombre de la asignatura con el \a nombre especificado será actualizado a \a nuevoNombre.
         */
        void modificarAsignatura(const string& nombre, const string& nuevoNombre);

        /**
         * @brief Obtiene el número total de estudiantes en el sistema.
         * @return El número total de estudiantes.
         */
        int numeroDeEstudiantes() const;

        /**
         * @brief Obtiene el número total de asignaturas en el sistema.
         * @return El número total de asignaturas.
         */
        int numeroDeAsignaturas() const;

        /**
         * @brief Lista todos los estudiantes en el sistema.
         * @post Se mostrará en la salida la información de todos los estudiantes.
         */
        void listarEstudiantes() const;

        /**
         * @brief Lista todas las asignaturas en el sistema.
         * @post Se mostrará en la salida la información de todas las asignaturas.
         */
        void listarAsignaturas() const;

        /**
         * @brief Lista todos los estudiantes matriculados en una asignatura específica.
         * @param asignatura El nombre de la asignatura.
         * @post Se mostrará en la salida la información de todos los estudiantes matriculados en \a asignatura.
         */
        void listarEstudiantesPorAsignatura(const string& asignatura) const;

        
};

#endif