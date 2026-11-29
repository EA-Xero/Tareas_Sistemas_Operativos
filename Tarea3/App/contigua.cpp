#include "asignacion.hpp"

bool asignar_contigua(Disco&, Archivo&) {
    return false;
}

void liberar_contigua(Disco&, const Archivo&) {}

int acceder_contigua(const Archivo&, int, int& accesos) {
    accesos = 0;
    return -1;
}