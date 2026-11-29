#include "asignacion.hpp"

bool asignar_indexada(Disco&, Archivo&) {
    return false;
}

void liberar_indexada(Disco&, const Archivo&) {}

int acceder_indexada(const Disco&, const Archivo&, int, int& accesos) {
    accesos = 0;
    return -1;
}