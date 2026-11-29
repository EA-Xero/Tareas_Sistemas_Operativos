#ifndef DISCO_HPP
#define DISCO_HPP

#include "estructuras.hpp"

void inicializar_disco(Disco& disco, const Configuracion& cfg);
double calcular_fragmentacion_externa(const Disco& disco);
int mayor_hueco_contiguo(const Disco& disco);

#endif