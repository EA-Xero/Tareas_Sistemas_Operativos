#include <iostream>
#include "estructuras.hpp"
#include "entrada.hpp"
#include "disco.hpp"
#include "simulacion.hpp"

using namespace std;

int main(int argc, char* argv[]) {
    // Definicion del objeto configuracion
    Configuracion cfg{};

    // si no se pudo leer la configuracion, cago programa
    if (!leer_configuracion(argc, argv, cfg)) {
        return 1;
    }

    // Definicion del objeto Disco
    Disco disco{};

    // inicializamos sus parametros internos
    inicializar_disco(disco, cfg);

    // Log de terminal para Debugging e informacion util
    cout << "Disco inicializado: " << disco.total_bloques << " bloques de "
         << disco.tam_bloque_kb << " KB (" << disco.bloques_libres << " libres).\n";

    // ejecuta la simulacion
    ejecutar_simulacion(disco, cfg);

    // Chao
    return 0;
} // le toy quitando las mayusculas a algunos comentarios y a otros no wujuju I'm lowk evil...