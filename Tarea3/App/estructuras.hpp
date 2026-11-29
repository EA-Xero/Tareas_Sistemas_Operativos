#ifndef ESTRUCTURAS_HPP
#define ESTRUCTURAS_HPP

#include <string>
#include <vector>

using namespace std;
// La programacion sin std es horrible, me canse con la tarea 2 ;/

// Es el estandar de 4 Bytes (32 bits) para direcciones de bloques 
constexpr int TAM_PUNTERO_BYTES = 4;

// Clase que indica que mecanismo utilizaremos en que simulacion, 
enum class Mecanismo {
    CONTIGUA,
    ENLAZADA,
    INDEXADA
};

// Indica Estructura de las variables de configuracion iniciales
struct Configuracion {
    int tam_disco_mb;
    int tam_bloque_kb;
    Mecanismo mecanismo;
    int min_archivo_kb;
    int max_archivo_kb;
};

// Indica Estructura de un bloque del disco
struct Bloque {
    bool ocupado = false;
    int id_archivo = -1;         // su predeterminado es que no existe el archivo
    int siguiente = -1;          // Asignacion enlazada (-1 = fin)
    bool es_indice = false;      // Asignacion indexada
    vector<int> punteros;   // Tabla de punteros si es bloque indice
};

// Indica Estructura de un Archivo
struct Archivo {
    int id;
    string nombre;
    int tam_kb;
    int bloque_inicio = -1;         // Contigua y enlazada
    int bloque_indice = -1;         // Indexada (primer bloque indice)
    int cantidad_bloques_datos = 0; // Bloques reales de datos
    vector<int> bloques;       // Seguimiento de bloques asignados
};

// Indica Estructura del Disco
struct Disco {
    int total_bloques;
    int tam_bloque_kb;
    int bloques_libres;
    vector<Bloque> bloques;
    vector<Archivo> archivos;
};

// Estructura para las estadisticas de la simulacion
struct Estadisticas {
    int archivos_creados = 0;
    int archivos_eliminados = 0;
    long long total_accesos = 0;
    int cantidad_consultas = 0;
};

#endif