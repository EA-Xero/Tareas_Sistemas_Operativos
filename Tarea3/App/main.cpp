#include <iostream>
#include "estructuras.hpp"
#include "entrada.hpp"
#include "disco.hpp"
#include "simulacion.hpp"

int main(int argc, char* argv[]) {
    Configuracion cfg{};
    if (!leer_configuracion(argc, argv, cfg)) {
        return 1;
    }

    Disco disco{};
    inicializar_disco(disco, cfg);
    ejecutar_simulacion(disco, cfg);

    std::cout << "Estructura base compilada correctamente.\n";
    return 0;
}