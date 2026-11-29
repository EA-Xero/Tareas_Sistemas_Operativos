#include "asignacion.hpp"

bool asignar_enlazada(Disco&, Archivo&) {
    return false;
}

void liberar_enlazada(Disco&, const Archivo&) {}

int acceder_enlazada(const Disco&, const Archivo&, int, int& accesos) {
    accesos = 0;
    return -1;
}