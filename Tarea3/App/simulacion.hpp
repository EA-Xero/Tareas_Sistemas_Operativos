#ifndef SIMULACION_HPP
#define SIMULACION_HPP

#include "estructuras.hpp"

// ejecuta la simulacion temporal (1 tick = 1 s) hasta que no se pueda asignar un archivo.
// variables de entorno opcionales:
//   SIM_TICK_MS = duracion de un tick en ms (default 1000; 0 = sin espera, para pruebas)
//   SIM_SEED    = semilla del generador aleatorio (reproducibilidad)
//   SIM_QUIET   = 1 para imprimir solo eventos de acceso y el resumen final
void ejecutar_simulacion(Disco& disco, const Configuracion& cfg);

#endif
