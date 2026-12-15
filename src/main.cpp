/**
 * @file main.cpp
 * @brief Archivo de pruebas. Programa principal.
 * 
 * @author Fernando Molina Ríos, Jose Luis Martín García, Toni Verger Vallespir
 * @date 10/12/2026
 */


#include "sistema_matriculas.h"

#include <cstdlib> // para exit() y atoi()
#include <fstream> // lectura de archivos
#include <iostream> // permite cin y cout
#include <set>
#include <string>

using namespace std;

/* =========================
 Funciones auxiliares de entrada
 ========================= */

/**
 * @brief Lee un entero por teclado, repitiendo hasta que la entrada sea válida.
 * @param mensaje Texto que se muestra al usuario.
 * @param minimo Valor mínimo aceptado.
 * @return El entero leído (>= minimo).
 */
int leerEntero(const string& mensaje, int minimo){
    int valor;
    bool valido = false;

    while(!valido){
        cout << mensaje;
        cin >> valor;

        if(cin.eof()){ // cin.eof comprueba si se ha terminado la entrada (si ocurre, salimos del programa)
            cout << "\nEntrada cerrada. Saliendo...\n";
            exit(0);
        }

        if(cin.fail()){ // se escribió algo que no es un número
            cout << "ERROR. Debes introducir un numero entero.\n";
            cin.clear(); // limpia el estado de error de cin para que permita nuevas lecturas.

        }else if(cin.peek() != '\n'){ // comprueba que no hay caracteres que sobren. Por ejemplo "3x"
            cout << "ERROR. Debes introducir un numero entero.\n";

        }else if(valor < minimo){ 
            cout << "ERROR. El valor debe ser mayor o igual que " << minimo << ".\n";

        }else{
            valido = true;
        }

        cin.ignore(1000, '\n'); // descartamos el resto de la línea
    }

    return valor;
}

/**
 * @brief Lee un texto no vacío por teclado.
 * @param mensaje Texto que se muestra al usuario.
 * @return El texto leído.
 */
string leerTexto(const string& mensaje){
    string texto;

    do{
        cout << mensaje;
        getline(cin, texto); // leemos la línea completa, incluso los espacios.

        if(cin.eof()){
            cout << "\nEntrada cerrada. Saliendo...\n";
            exit(0);
        }

        if(texto.empty()){
            cout << "ERROR. El texto no puede estar vacio.\n";
        }
    }while(texto.empty());

    return texto;
}

/**
 * @brief Lee el número de plazas: -1 (ilimitadas) o un entero mayor que 0.
 */
int leerPlazas(){
    int plazas;

    do{
        plazas = leerEntero("Numero de plazas (-1 = ilimitadas): ", -1);
        if(plazas == 0){
            cout << "ERROR. Usa -1 (ilimitadas) o un numero mayor que 0.\n";
        }
    }while(plazas == 0);

    return plazas;
}

string textoResultado(ResultadoMatricula r){
    switch(r){
        case ResultadoMatricula::MATRICULADO:    return "Matriculado correctamente.";
        case ResultadoMatricula::YA_MATRICULADO: return "El estudiante ya estaba matriculado en esa asignatura.";
        case ResultadoMatricula::EN_ESPERA:      return "Asignatura llena: el estudiante pasa a la lista de espera.";
        case ResultadoMatricula::YA_EN_ESPERA:   return "El estudiante ya estaba en la lista de espera.";
    }
    return "";
}

/**
 * @brief Comprueba que existan el estudiante y la asignatura, y muestra el error si no.
 * @return true si existen los dos.
 */
bool existenAmbos(const SistemaMatriculas& sistema, int id, const string& asignatura){ 
    bool ok = true;

    if(!sistema.existeEstudiante(id)){
        cout << "ERROR. El estudiante no existe.\n";
        ok = false;
    }
    if(!sistema.existeAsignatura(asignatura)){
        cout << "ERROR. La asignatura no existe.\n";
        ok = false;
    }

    return ok;
}

/* =========================
 Carga desde ficheros
 ========================= */

/**
 * @brief Carga estudiantes, asignaturas y matrículas desde una carpeta.
 * @param sistema Sistema donde se cargan los datos.
 * @param carpeta Carpeta con estudiantes.txt, asignaturas.txt y matriculas.txt.
 * @note Formato: líneas "id;nombre", "nombre;plazas" e "id;asignatura".
 * Las líneas vacías o que empiezan por # se ignoran. Las líneas con
 * datos repetidos o inexistentes se ignoran.
 */
void cargarDatos(SistemaMatriculas& sistema, const string& carpeta){
    string nombres[3] = {"estudiantes.txt", "asignaturas.txt", "matriculas.txt"};

    for(int i = 0; i < 3; i++){
        ifstream f(carpeta + "/" + nombres[i]);

        if(!f){
            cout << "ERROR. No se pudo abrir " << carpeta << "/" << nombres[i] << "\n";
            return;
        }

        string linea;
        int cargadas = 0;

        while(getline(f, linea)){
            if(linea.empty() || linea[0] == '#'){
                continue;
            }

            size_t pos = linea.find(';');
            if(pos == string::npos){
                continue;
            }
            string a = linea.substr(0, pos);
            string b = linea.substr(pos + 1);

            if(i == 0){
                int id = atoi(a.c_str());
                if(!sistema.existeEstudiante(id)){
                    sistema.altaEstudiante(id, b);
                    cargadas++;
                }
            }else if(i == 1){
                if(!sistema.existeAsignatura(a)){
                    sistema.crearAsignatura(a, atoi(b.c_str()));
                    cargadas++;
                }
            }else{
                int id = atoi(a.c_str());
                if(sistema.existeEstudiante(id) && sistema.existeAsignatura(b)){
                    sistema.matricularEstudiante(id, b);
                    cargadas++;
                }
            }
        }
        cout << nombres[i] << ": " << cargadas << " lineas cargadas.\n";
    }
}

/* =========================
 Menú
 ========================= */

void mostrarMenu(){
    cout << "\n===== SISTEMA DE MATRICULAS =====\n"
         << " 1. Alta de estudiante\n"
         << " 2. Baja de estudiante\n"
         << " 3. Crear asignatura\n"
         << " 4. Eliminar asignatura\n"
         << " 5. Matricular estudiante\n"
         << " 6. Desmatricular estudiante\n"
         << " 7. Listar estudiantes\n"
         << " 8. Listar asignaturas\n"
         << " 9. Asignaturas de un estudiante\n"
         << "10. Estudiantes de una asignatura\n"
         << "11. Lista de espera de una asignatura\n"
         << "12. Modificar nombre de estudiante\n"
         << "13. Renombrar asignatura\n"
         << "14. Borrar matriculas de un estudiante\n"
         << "15. Borrar matriculas de una asignatura\n"
         << "16. Cargar datos desde ficheros\n"
         << " 0. Salir\n";
}

int main(){
    SistemaMatriculas sistema;
    int opcion;

    do{
        mostrarMenu();
        opcion = leerEntero("Opcion: ", 0);

        switch(opcion){
            case 0:
                cout << "Hasta pronto.\n";
                break;

            case 1:{
                int id = leerEntero("ID del estudiante: ", 0);
                string nombre = leerTexto("Nombre: ");
                if(sistema.existeEstudiante(id)){
                    cout << "ERROR. Ya existe un estudiante con ese ID.\n";
                }else{
                    sistema.altaEstudiante(id, nombre);
                    cout << "Estudiante dado de alta.\n";
                }
                break;
            }

            case 2:{
                int id = leerEntero("ID del estudiante: ", 0);
                if(!sistema.existeEstudiante(id)){
                    cout << "ERROR. El estudiante no existe.\n";
                }else{
                    sistema.bajaEstudiante(id);
                    cout << "Estudiante dado de baja.\n";
                }
                break;
            }

            case 3:{
                string nombre = leerTexto("Nombre de la asignatura: ");
                int plazas = leerPlazas();
                if(sistema.existeAsignatura(nombre)){
                    cout << "ERROR. La asignatura ya existe.\n";
                }else{
                    sistema.crearAsignatura(nombre, plazas);
                    cout << "Asignatura creada.\n";
                }
                break;
            }

            case 4:{
                string nombre = leerTexto("Nombre de la asignatura: ");
                if(!sistema.existeAsignatura(nombre)){
                    cout << "ERROR. La asignatura no existe.\n";
                }else{
                    sistema.eliminarAsignatura(nombre);
                    cout << "Asignatura eliminada.\n";
                }
                break;
            }

            case 5:{
                int id = leerEntero("ID del estudiante: ", 0);
                string asig = leerTexto("Nombre de la asignatura: ");
                if(existenAmbos(sistema, id, asig)){
                    cout << textoResultado(sistema.matricularEstudiante(id, asig)) << "\n";
                }
                break;
            }

            case 6:{
                int id = leerEntero("ID del estudiante: ", 0);
                string asig = leerTexto("Nombre de la asignatura: ");
                if(existenAmbos(sistema, id, asig)){
                    sistema.desmatricularEstudiante(id, asig);
                    cout << "Operacion realizada.\n";
                }
                break;
            }

            case 7:
                sistema.listarEstudiantes(cout);
                break;

            case 8:
                sistema.listarAsignaturas(cout);
                break;

            case 9:{
                int id = leerEntero("ID del estudiante: ", 0);
                if(!sistema.existeEstudiante(id)){
                    cout << "ERROR. El estudiante no existe.\n";
                }else{
                    set<Asignatura> asignaturas = sistema.getAsignaturasPorEstudiante(id);
                    if(asignaturas.empty()){
                        cout << "El estudiante no esta matriculado en ninguna asignatura.\n";
                    }else{
                        cout << "Asignaturas de " << sistema.getEstudiante(id).getNombre() << ":\n";
                        for(const Asignatura& a : asignaturas){
                            cout << "  - " << a.getNombre() << "\n";
                        }
                    }
                }
                break;
            }

            case 10:{
                string asig = leerTexto("Nombre de la asignatura: ");
                sistema.listarEstudiantesPorAsignatura(asig, cout);
                break;
            }

            case 11:{
                string asig = leerTexto("Nombre de la asignatura: ");
                if(!sistema.existeAsignatura(asig)){
                    cout << "ERROR. La asignatura no existe.\n";
                }else{
                    sistema.listarEspera(asig, cout);
                }
                break;
            }

            case 12:{
                int id = leerEntero("ID del estudiante: ", 0);
                string nombre = leerTexto("Nuevo nombre: ");
                if(!sistema.existeEstudiante(id)){
                    cout << "ERROR. El estudiante no existe.\n";
                }else{
                    sistema.modificarEstudiante(id, nombre);
                    cout << "Estudiante modificado.\n";
                }
                break;
            }

            case 13:{
                string antiguo = leerTexto("Nombre actual de la asignatura: ");
                string nuevo = leerTexto("Nuevo nombre: ");
                if(!sistema.existeAsignatura(antiguo)){
                    cout << "ERROR. La asignatura no existe.\n";
                }else if(antiguo == nuevo){
                    cout << "ERROR. El nombre nuevo es igual al actual.\n";
                }else if(sistema.existeAsignatura(nuevo)){
                    cout << "ERROR. Ya existe una asignatura con el nombre nuevo.\n";
                }else{
                    sistema.modificarAsignatura(antiguo, nuevo);
                    cout << "Asignatura renombrada.\n";
                }
                break;
            }

            case 14:{
                int id = leerEntero("ID del estudiante: ", 0);
                if(!sistema.existeEstudiante(id)){
                    cout << "ERROR. El estudiante no existe.\n";
                }else{
                    sistema.borrarMatriculasEstudiante(id);
                    cout << "Matriculas del estudiante borradas.\n";
                }
                break;
            }

            case 15:{
                string asig = leerTexto("Nombre de la asignatura: ");
                if(!sistema.existeAsignatura(asig)){
                    cout << "ERROR. La asignatura no existe.\n";
                }else{
                    sistema.borrarMatriculasAsignatura(asig);
                    cout << "Matriculas de la asignatura borradas.\n";
                }
                break;
            }

            case 16:{
                string carpeta = leerTexto("Carpeta con los ficheros (ej. datos_prueba): ");
                cargarDatos(sistema, carpeta);
                break;
            }

            default:
                cout << "ERROR. Opcion no valida (elige entre 0 y 16).\n";
                break;
        }

    }while(opcion != 0);

    return 0;
}