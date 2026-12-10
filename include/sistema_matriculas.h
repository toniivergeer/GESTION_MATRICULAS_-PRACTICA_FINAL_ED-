/**
 * @file sistema_matriculas.h
 * @brief Declaración de la clase SistemaMatriculas.
 * 
 * @author Fernando Molina Ríos, Jose Luis Martín García, Toni Verger Vallespir
 * @date 10/12/2026
 */

#ifndef SISTEMA_MATRICULAS_H
#define SISTEMA_MATRICULAS_H

#include "estudiante.h"
#include "asignatura.h"
#include "gestor_cupos.h"

#include <map>
#include <set>
#include <string>

using namespace std;

/**
 * @class ResultadoMatricula
 * @brief Resultado de intentar matricular a un estudiante en una asignatura.
 */
enum class ResultadoMatricula{
    MATRICULADO,        // Se ha matriculado (hay plaza).
    YA_MATRICULADO,     // Ya estaba matriculado.
    EN_ESPERA,          // La asignatura está llena (el estudiante pasa a la lista de espera).
    YA_EN_ESPERA        // El estudiante ya estaba en la lista de espera.
};

/**
 * @class SistemaMatriculas.
 * @brief Representa el Sistema de Matriculas de una universidad.
 */
class SistemaMatriculas {
    private:
        // Estos atributos almacenan la información de los estudiantes, asignaturas y matrículas.
        // Dada sus tipos de valores, no es necesario implementar sobrecargas de operadores de comparación, 
        // ya que los tipos de datos utilizados (int y string) ya tienen implementadas las comparaciones necesarias.
        map<int, Estudiante> estudiantes; // ID -> Estudiante
        set<string> asignaturas; // Asignaturas únicas
        map<string, set<int>> matriculas; // Asignatura -> IDs estudiantes
        GestorCupos cupos;
    public:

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
         * @pre El ID del estudiante no debe ser negativo.
         * @post Se verifica la existencia del estudiante en el sistema.
         * @return true si el estudiante existe, false en caso contrario.
         */
        bool existeEstudiante(int id) const;

        /**
         * @brief Comprueba si una asignatura existe en el sistema por su nombre.
         * @param nombre El nombre de la asignatura.
         * @pre El nombre de la asignatura no debe estar vacío.
         * @return true si la asignatura existe, false en caso contrario.
         */
        bool existeAsignatura(const string& nombre) const;

        /**
         * @brief Comprueba si una matrícula existe en el sistema (si un estudiante está matriculado en una asignatura específica).
         * @param id El ID del estudiante.
         * @param asignatura El nombre de la asignatura.
         * @pre El estudiante con el ID \a id debe existir en el sistema.
         * @pre La asignatura con el nombre \a asignatura debe existir en el sistema
         * @return true si la matrícula existe, false en caso contrario.
         */
        bool existeMatricula(int id, const string& asignatura) const;

        /**
         * @brief Añade un nuevo estudiante al sistema.
         * @param id El ID del estudiante a añadir.
         * @param nombre El nombre del estudiante.
         * @pre El estudiante con el ID \a id no debe existir en el sistema.
         * @post Se creará un nuevo estudiante con el ID y nombre proporcionados.
         */
        void altaEstudiante(int id, const string& nombre);

        /**
         * @brief Añade una nueva asignatura al sistema.
         * @param nombre El nombre de la asignatura a añadir.
         * @param plazas Número de plazas máximo en la que estudiantes pueden matricularse.
         * @pre La asignatura con el nombre \a nombre no debe existir en el sistema.
         * @post Se creará una nueva asignatura con el nombre proporcionado.
         */
        void crearAsignatura(const string& nombre, int plazas = -1);
    
        /**
         * @brief Matricula un estudiante en una asignatura.
         * @param id El ID del estudiante a matricular.
         * @param asignatura El nombre de la asignatura.
         * @pre El estudiante con el ID \a id debe existir en el sistema.
         * @pre La asignatura con el nombre \a asignatura debe existir en el sistema
         * @post El estudiante con el ID \a id será matriculado en la asignatura \a asignatura.
         * @return Estado de la matrícula (variable de ResultadoMatricula).
         */
        ResultadoMatricula matricularEstudiante(int id, const string& asignatura);
    
        /**
         * @brief Desmatricula un estudiante de una asignatura.
         * @param id El ID del estudiante a desmatricular.
         * @param asignatura El nombre de la asignatura.
         * @pre El estudiante con el ID \a id debe existir en el sistema.
         * @pre La asignatura con el nombre \a asignatura debe existir en el sistema
         * @post El estudiante con el ID \a id será desmatriculado de la asignatura \a asignatura.
         */
        void desmatricularEstudiante(int id, const string& asignatura);

        /**
         * @brief Borra un estudiante del sistema, junto con todas sus matrículas.
         * @param id El ID del estudiante a borrar.
         * @pre El estudiante con el ID \a id debe existir en el sistema.
         * @post Se eliminará el estudiante y todas las matrículas asociadas a él.
         */
        void bajaEstudiante(int id);

        /**
         * @brief Borra una asignatura del sistema, junto con todas las matrículas asociadas.
         * @param nombre El nombre de la asignatura a borrar.
         * @pre La asignatura con el nombre \a nombre debe existir en el sistema.
         * @post Se eliminará la asignatura y todas las matrículas asociadas a ella.
         */
        void eliminarAsignatura(const string& nombre);

        /**
         * @brief Borra todas las matrículas de un estudiante específico.
         * @param id El ID del estudiante al que se le borrarán las matrículas.
         * @pre El estudiante con el ID \a id debe existir en el sistema.
         * @post Se eliminarán todas las matrículas asociadas al estudiante \a id.
         */
        void borrarMatriculasEstudiante(int id);

        /**
         * @brief Borra todas las matrículas de una asignatura específica.
         * @param nombre El nombre de la asignatura de la que se borrarán las matrículas.
         * @pre La asignatura con el nombre \a nombre debe existir en el sistema.
         * @post Se eliminarán todas las matrículas asociadas a la asignatura \a nombre.
         */
        void borrarMatriculasAsignatura(const string& nombre);

        /**
         * @brief Modifica el nombre de un estudiante existente.
         * @param id El ID del estudiante a modificar.
         * @param nuevoNombre El nuevo nombre del estudiante.
         * @pre El estudiante con el ID \a id debe existir en el sistema.
         * @post El nombre del estudiante con el \a id especificado será actualizado a \a nuevoNombre.
         */
        void modificarEstudiante(int id, const string& nuevoNombre);
    
        /**
         * @brief Modifica el nombre de una asignatura existente.
         * @param nombre El nombre de la asignatura a modificar.
         * @param nuevoNombre El nuevo nombre de la asignatura.
         * @pre La asignatura con el nombre \a nombre debe existir en el sistema.
         * @pre La nueva asignatura con el nombre \a nuevoNombre no debe existir en el sistema.
         * @pre El nombre de la asignatura a modificar no puede ser el mismo que el nuevo nombre.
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
         * @brief Modifica el número de plazas de una asignatura.
         * @param nombre Nombre de la asignatura.
         * @param plazas Número de plazas nuevo (-1 = ilimitadas)
         * @pre La asignatura debe existir.
         * @pre El nuevo cupo debe ser -1 o mayot que las plazas ocupadas.
         * @post Se actualiza el cupo y los estudiantes que estaban como promocionados, pasan a matriculados.
         * @throw invalid_argument si la asignatura no existe, o el cupo no es válido.
         * @note Delega la mayor parte de la funcionalidad al método establecerCupo() de gestor_cupos.
         */
        void establecerCupo(const string& nombre, int plazas);
        /**
         * @brief Lista todos los estudiantes en el sistema.
         * @param os El flujo de salida donde se mostrará la información de los estudiantes.
         * @post Se mostrará en la salida la información de todos los estudiantes.
         */
        void listarEstudiantes(ostream& os) const;

        /**
         * @brief Lista todas las asignaturas en el sistema.
         * @param os El flujo de salida donde se mostrará la información de las asignaturas.
         * @post Se mostrará en la salida la información de todas las asignaturas.
         */
        void listarAsignaturas(ostream& os) const;

        /**
         * @brief Lista todos los estudiantes matriculados en una asignatura específica.
         * @param asignatura El nombre de la asignatura.
         * @param os El flujo de salida donde se mostrará la información de los estudiantes.
         * @post Se mostrará en la salida la información de todos los estudiantes matriculados en \a asignatura.
         */
        void listarEstudiantesPorAsignatura(const string& asignatura, ostream& os) const;

        /**
         * @brief Muestra la lista de espera de una asignatura.
         * @param nombre Nombre de la asignatura.
         * @param os Flujo de salida.
         * @pre La asignaura DEBE existir.
         * @throw invalid_argument si la asignatura no existe.
         * @note Delega la mayor parte de la funcionalidad al método listarEspera() de gestor_cupos.
         */
        void listarEspera(const string& nombre, ostream& os) const;

        
};

#endif