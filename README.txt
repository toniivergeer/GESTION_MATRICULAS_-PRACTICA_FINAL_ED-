==============================================================================
 PRACTICA FINAL - ESTRUCTURAS DE DATOS
 Sistema de gestión de matrículas universitarias
 Universidad de Granada - Curso 2026/27
==============================================================================

Autores:
  - Fernando Molina Rios
  - Jose Luis Martin Garcia
  - Toni Verger Vallespir

------------------------------------------------------------------------------
0. INTRODUCCIÓN
------------------------------------------------------------------------------

En este documento se ha recopilado toda la información en relación al proyecto
realizado para la práctica final de Estructura de Datos. El proyecto se basa en
un sistema en C++ capaz de gestionar matrículas universitarias basadas en una gestión
que se organiza mediante un número de plazas. Para ello, hemos organizado el
proyecto en las diferentes clases:

	* Estudiante: almacena la información de un estudiante del sistema.

	* Asignatura: representa la información de una asignatura y almacena su
			información.

	* SistemaMatriculas: Es la clase más importante: almacena y se encarga
			de toda la gestión de las matrículas entre los estudiantes
			y asignaturas disponibles.

	* GestorCupos: Una clase auxiliar opcional que hemos creado para controlar
			las plazas ocupadas, disponibles y las listas de espera.


------------------------------------------------------------------------------
1. QUÉ SE HA HECHO Y CÓMO SE HA HECHO
------------------------------------------------------------------------------

1.1. ESTRUCTURA DEL CÓDIGO

	Makefile	Compilación del proyecto.
	include/ 	Cabeceras (.h) con la documentación Doxygen.
  	src/      	Implementaciones (.cpp), junto con main.cpp.
	doc/		Elementos generados por Doxygen, junto con index.html
	datos/		Ficheros de datos de prueba para el programa.

1.2. ESTRUCTURAS DE DATOS QUE HEMOS USADO


SistemaMatriculas tiene las siguientes estructuras de datos:
  
map<int, Estudiante>	estudiantes   (ID (clave), Estudiante (asociado)):

Usamos map ya que la búsqueda, inserción y borrado por ID se realiza en O(log n),
al usar las estructuras propias que nos ofrece map. Como nos pide el enunciado, el 
recorrido  da los estudiantes ya ordenados por identificador, y la clave es única, 
lo que garantiza que no haya dos estudiantes con el mismo ID.

set<string>            	asignaturas   (asignaturas sin duplicados)

Gracias a la estructura set, se garantiza que las asignaturas no se dupliquen y que 
el listado salga ordenado alfabéticamente. Las operaciones se realizan en O(log n).

map<string, set<int>>  	matriculas    (asignatura (clave), IDs matriculados (asociado))
 
Usando cada asignatura como clave, le asociamos un conjunto de estudiantes matriculados. 
Al ser un set de IDs, es imposible tener una matricula duplicada y las consultas son
O(log n). Cada asignatura tiene siempre su entrada en este map (aunque no tenga
ningún estudiante matriculado, lo que implica un set vacío).


Seguidamente, el criterio de ordenación que hemos usado para el proyecto se basa en
el solicitado por el enunciado.
	- Estudiante se ordena por su identificador (ID).
	- Asignatura se ordena alfabéticamente por su nombre.


Las estructuras de datos planteadas en su conjunto cumplen varias funcionalidades:
	+ Alta, baja y modificación de estudiantes.
	+ Creación, eliminación y modificación de asignaturas.
	+ Matricular y desmatricular estudiantes.
	+ Diferentes listados que muestran la información almacenadas.
		- Listado de estudiantes ordenados.
		- Listado de asignaturas
		- Estudiantes de una asignatura.
		- Asignaturas de un estudiante.

(Al dar de baja a un estudiante se eliminan todas sus matriculas y esperas).
(Al eliminar una asignatura se eliminan sus matriculas, su cupo y su espera).

1.3. PARTE OPCIONAL Y SU ESTRUCTURA DE DATOS

Para la parte opcional, planteamos que cada asignatura puede tener un número máximo 
de matriculados, denominado cupo. Si una asignatura está llena, el estudiante que 
intente matricularse pasará a una lista de espera, y no será hasta que alguien se 
desmatricule que el primero de dicha lista pase a estar matriculado. Si se quisiera 
ampliar el cupo, entrarían tantos promocionados posibles hasta vaciar la lista, o bien 
llenar de nuevo la asignatura. Finalmente, consideramos la opción de una asignatura sin 
restricción de plazas, para mantener la coherencia inicial del enunciado, por lo que un 
cupo = -1 indica que tiene plazas ilimitadas; y será su valor por defecto.

Como pide el enunciado, hemos usado estructuras de datos diferentes a set y map:



unordered_map<string, InfoCupo>	(asignatura (clave) -> cupo (asociado)):

Solo se busca por nombre de asignatura y no se necesita orden, por lo que el acceso es 
O(1) en media frente al O(log n) de map.

list<int>                        lista de espera de cada asignatura

La lista de espera respeta el orden de llegada mediante FIFO. Hemos usado list ya
que, a diferencia de la estructura de datos queue, esta sí nos permite borrar un
elemento de en medio de la lista (situaciones en las que un estudainte en espera
decide cancelar). Además, al ser O(1), es más eficiente que otras estructuras como
vector o deque, que tienen que desplazar el resto de elementos.

InfoCupos

Estructura auxiliar que agrupa plazas, plazas ocupadas y lista de espera, de modo que
cada operación necesita una sola búsqueda en el unordered_map.


Como hemos especificado anteriormente, GestorCupos es una clase auxilaiar y no
conoce a SistemaMatriculas: solo se encarga de las plazas y estudiantes en espera.
SistemaMatriculas aprovecha sus funcionalidades en distintos métodos: 
	+ matricularEstudiante
	+ desmatricularEstudiante
	+ bajaEstudiante
	+ crearAsignatura
	+ eliminarAsignatura
  	+ modificarAsignatura
	+ establecerCupo

Es importante saber que en todo momento se mantiene sincronizado el numero de plazas 
ocupadas con el de matriculados.


1.4. ANÁLISIS DE EFICIENCIA

	Operacion                                   	Coste
    	------------------------------------------  	------------------------------
    	Insertar/buscar/borrar en set o map     	    O(log n)  (árbol equilibrado)
    	Recorrer un set/map ordenado                	O(n)
    	Buscar/insertar en unordered_map            	O(1) en media, O(n) peor caso
    	list: insertar al final / sacar el primero  	O(1)
    	list: borrar con iterador                   	O(1)
    	list: buscar un ID (comprobar duplicados)   	O(w), w = longitud de la espera
    	Matricular / desmatricular                  	O(log n) + O(w) en la espera
    	Asignaturas de un estudiante                	O(A log n), recorre las A asignaturas
                                             
(Este análisis ha sido posible gracias a la ayuda de un LLM que nos ha confirmado los
datos. La comprobación y el desarrollo de la tabla ha sido revisada por los autores).

Como las operaciones principales, las que en las pruebas tienen un mayor número de datos,
tienen un crecimiento logarítmico, el sistema cuenta con una buena escalabilidad.


1.5. PRUEBAS

Como solicitaba el enunciado, se ha creado un programa de pruebas que ejecuta, con 
comprobaciones automáticas, los casos del enunciado y los de la parte opcional. Se
puede ver gracias al menú interactivo del programa.

Permite probar todas las funcionalidades indicadas anteriormente, además de cargar
datos desde ficheros de pruebas creados gracias a Inteligencia Artificial.


1.6. COMPILACIÓN

El proyecto incluye un Makefile en la raiz del proyecto, junto con el Doxyfile y
el README.txt. El Makefile se encarga de compilar los ficheros, mediante g++ con
-std=c++17 -Wall -Wextra. 

Gracias a una herramienta LLM, hemos aprendido que podemos generar objetivos en
make, y nos ha ayudado a realizar los siguientes:

make          	Compila el proyecto y genera el ejecutable.
make doc	Genera o actualiza la documentación Doxygen.
make clean 	Borra el ejecutable generado durante la compilación.


------------------------------------------------------------------------------
2. PARTICIPACIÓN DE CADA MIEMBRO
------------------------------------------------------------------------------

La participación de cada miembro ha ayudado a la resolución del proyecto.

La clase Estudiante y la clase Asignatura han sido mayormente realizadas por
Jose Luis Martín García, que posteriormente ha sido corregida por Toni Verger Vallespir.

La clase GestorCupos ha sido realizada por Jose Luis Martín García y Fernando Molina
Ríos, que posteriormente ha sido corregida por Toni Verger Vallespir.

La clase SistemaMatriculas ha sido completamente realizada por Toni Verger Vallespir.
Posteriormente, ha sido modificada por Jose Luis Martín García y Fernando Molina
Ríos, que la han adaptado a sus nuevas funcionalidades. Finalmente corregido
por Toni Verger Vallespir.

La clase Main ha sido realizada por Jose Luis Martín García y Fernando Molina Ríos.

La documentación ha sido realizada por los principales modificadores de cada fichero.
La generación del Makefile y del Doxyfile ha sido realizado por Toni Verger Vallespir.

La realización del README.txt ha sido gracias a Fernando Molina Ríos que ha realizado
un guión, y posteriormente completado por Jose Luis Martín García y Toni Verger Vallespir.

Independientemente del nivel de participación, todos los participantes han sido
esenciales para la resolución del trabajo. Además, todos conocen las funcionalidades del código, 
incluidas aquellas secciones en las que no han trabajado de forma prioritaria. Por este motivo, 
todos los miembros del equipo están capacitados para defender el trabajo.


------------------------------------------------------------------------------
3. USO DE LLM (INTELIGENCIA ARTIFICIAL)
------------------------------------------------------------------------------

Consideramos que la Inteligencia Artificial es una herramienta muy útil y que debe ser
usada, siempre con precaución. 

Se han utilizado asistentes de IA como Claude y ChatGPT para este trabajo. Su
uso concreto ha sido el siguiente:

Guía y orientación: 
Para entender correctamente el enunciado y plantear los pasos, el uso de LLM ha sido
vital para organizar correctamente el orden de resolución. Además, nos ha guiado para
decidir qué estructura de datos sería idónea para la parte opcional de este trabajo.
La decisión final ha sido de los autores del trabajo; únicamente nos hemos basado en
los consejos que nos ha dado. 

Parte opcional:
Una vez empezamos a crear la clase GestorCupos, hubo dudas sobre como el diseño podría
integrarse con el resto de trabajo. En este sentido, la Inteligencia Artificial ha sido
clave para ayudarnos a relacionar correctamente las clases: creación de clases enum para
tratar mejor los datos; la declaración de algunos métodos como buscarEnEspera(), la
implementación ha sido realizada por los autores; corrección de errores.

Corrección de errores:
Consideramos que en algunos casos es muy eficiente permitir que un LLM revise nuestro
código para encontrar pequeños errores lógicos o de compilación. Cabe destacar que en
ningún momento un LLM ha tenido permiso para modificar los archivos; simplemente nos
ha dado consejos y avisos sobre errores. Las correcciones siempre han sido aplicadas por
los miembros del equipo.
Algunos ejemplos son: La inconsistencia entre asignaturas y matriculas al vaciar las matriculas
de una asignatura (borrar la clave del map en lugar de vaciar su set) y los casos limite
de baja, renombrado y cupos.

Ficheros de prueba:
Los ficheros de prueba con datos ficticios de estudiantes y asignaturas han sido realizados
por Inteligencia Artificial. Posteriormente han sido comprobado por los autores.

Programa principal y menú:
La Inteligencia Artificial también ha sido de gran ayuda para la realización del menú del
main.cpp; aunque el código ha sido revisado y corregido por los autores.


Todo el código ha sido leído y comprendido por los miembros del equipo, que
pueden explicarlo y defenderlo.

==============================================================================