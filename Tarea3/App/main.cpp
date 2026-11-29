#include <iostream>
#include "estructuras.hpp"
#include "entrada.hpp"
#include "disco.hpp"
#include "simulacion.hpp"

using namespace std;

int main(int argc, char* argv[]) {
    // Definicion del objeto configuracion
    Configuracion cfg{};

    // Si no se pudo leer la configuracion, cago programa
    if (!leer_configuracion(argc, argv, cfg)) {
        return 1;
    }

    // Definicion del objeto Disco
    Disco disco{};

    // Inicializamos sus parametros internos
    inicializar_disco(disco, cfg);

    // Log de terminal para Debug e informacion util
    cout << "Disco inicializado: " << disco.total_bloques << " bloques de "
         << disco.tam_bloque_kb << " KB (" << disco.bloques_libres << " libres).\n";

    // Ejecuta la simulacion
    ejecutar_simulacion(disco, cfg);

    // Chao
    return 0;
}