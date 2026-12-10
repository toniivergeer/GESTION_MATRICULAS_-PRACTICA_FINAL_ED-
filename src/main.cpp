#include "sistema_matriculas.h"

#include <cassert>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

int main() {
    SistemaMatriculas sistema;

    cout << "=== PRUEBAS DEL SISTEMA DE MATRICULAS ===\n\n";

    // 1. Alta de estudiantes y creación de asignaturas.
    sistema.altaEstudiante(1, "Ana");
    sistema.altaEstudiante(2, "Luis");
    sistema.altaEstudiante(3, "Marta");
    sistema.altaEstudiante(4, "Pedro");
    sistema.altaEstudiante(5, "Lucia");
    sistema.altaEstudiante(6, "Carlos");

    sistema.crearAsignatura("ED", 2);
    sistema.crearAsignatura("SO", 1);

    assert(sistema.numeroDeEstudiantes() == 6);
    assert(sistema.numeroDeAsignaturas() == 2);
    cout << "[OK] Altas y creacion de asignaturas\n";

    // 2. Matrículas, lista de espera y matrícula duplicada.
    assert(sistema.matricularEstudiante(1, "ED") == ResultadoMatricula::MATRICULADO);
    assert(sistema.matricularEstudiante(2, "ED") == ResultadoMatricula::MATRICULADO);
    assert(sistema.matricularEstudiante(3, "ED") == ResultadoMatricula::EN_ESPERA);
    assert(sistema.matricularEstudiante(3, "ED") == ResultadoMatricula::YA_EN_ESPERA);
    assert(sistema.existeMatricula(1, "ED"));
    assert(!sistema.existeMatricula(3, "ED"));

    ostringstream espera;
    sistema.listarEspera("ED", espera);
    assert(espera.str().find("3") != string::npos);
    cout << "[OK] Matriculas, espera y deteccion de estudiante ya en espera\n";

    // 3. Desmatricular y promocionar al primero de la espera.
    sistema.desmatricularEstudiante(1, "ED");
    assert(!sistema.existeMatricula(1, "ED"));
    assert(sistema.existeMatricula(3, "ED"));
    cout << "[OK] Desmatriculacion y promocion\n";

    // 4. Borrar matrículas de un estudiante: debe promocionar al siguiente.
    assert(sistema.matricularEstudiante(4, "ED") == ResultadoMatricula::EN_ESPERA);
    sistema.borrarMatriculasEstudiante(2);
    assert(!sistema.existeMatricula(2, "ED"));
    assert(sistema.existeMatricula(4, "ED"));
    cout << "[OK] Borrado de matriculas de un estudiante y promocion\n";

    // 5. Borrar matrículas de una asignatura, conservando la asignatura.
    sistema.borrarMatriculasAsignatura("ED");
    assert(sistema.existeAsignatura("ED"));
    assert(!sistema.existeMatricula(3, "ED"));
    assert(!sistema.existeMatricula(4, "ED"));

    ostringstream esperaVacia;
    sistema.listarEspera("ED", esperaVacia);
    assert(esperaVacia.str().find("nadie en espera") != string::npos);
    assert(sistema.matricularEstudiante(1, "ED") == ResultadoMatricula::MATRICULADO);
    cout << "[OK] Vaciado de asignatura conservando su existencia y cupo\n";

    // 6. Renombrar asignatura conservando matrículas y lista de espera.
    assert(sistema.matricularEstudiante(2, "ED") == ResultadoMatricula::MATRICULADO);
    assert(sistema.matricularEstudiante(3, "ED") == ResultadoMatricula::EN_ESPERA);
    sistema.modificarAsignatura("ED", "ED-Nueva");
    assert(!sistema.existeAsignatura("ED"));
    assert(sistema.existeAsignatura("ED-Nueva"));
    assert(sistema.existeMatricula(1, "ED-Nueva"));
    assert(sistema.existeMatricula(2, "ED-Nueva"));

    ostringstream esperaRenombrada;
    sistema.listarEspera("ED-Nueva", esperaRenombrada);
    assert(esperaRenombrada.str().find("3") != string::npos);
    cout << "[OK] Renombrado conservando matriculas y lista de espera\n";

    // 7. Ampliar el cupo y comprobar la promoción.
    sistema.establecerCupo("ED-Nueva", 3);
    assert(sistema.existeMatricula(3, "ED-Nueva"));
    cout << "[OK] Ampliacion de cupo y promocion de estudiantes\n";

    // 8. Comprobar el borrado completo de una asignatura.
    sistema.eliminarAsignatura("ED-Nueva");
    assert(!sistema.existeAsignatura("ED-Nueva"));
    assert(sistema.numeroDeAsignaturas() == 1);
    cout << "[OK] Eliminacion completa de asignatura\n";

    // 9. Baja de estudiante y asignatura con plazas ilimitadas.
    sistema.crearAsignatura("PDOO"); // -1: plazas ilimitadas.
    assert(sistema.matricularEstudiante(5, "PDOO") == ResultadoMatricula::MATRICULADO);
    assert(sistema.matricularEstudiante(6, "PDOO") == ResultadoMatricula::MATRICULADO);
    sistema.bajaEstudiante(5);
    assert(!sistema.existeEstudiante(5));
    assert(sistema.existeMatricula(6, "PDOO"));
    cout << "[OK] Baja de estudiante y cupo ilimitado\n";

    // 10. Listados generales.
    sistema.listarEstudiantes(cout);
    sistema.listarAsignaturas(cout);
    sistema.listarEstudiantesPorAsignatura("PDOO", cout);
    sistema.listarEspera("PDOO", cout);

    cout << "\n=== TODAS LAS PRUEBAS HAN TERMINADO CORRECTAMENTE ===\n";
    return 0;
}
