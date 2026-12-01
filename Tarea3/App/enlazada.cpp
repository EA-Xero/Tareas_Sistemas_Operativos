#include "asignacion.hpp"

// bloques dispersos. cada uno guarda un puntero al siguiente (reduce el espacio util)
bool asignar_enlazada(Disco& d, Archivo& a) {
    long long bytes = static_cast<long long>(a.tam_kb) * 1024;
    long long util = payload_enlazada(d.tam_bloque_kb);
    if (util <= 0 || bytes <= 0) return false;
    long long n = (bytes + util - 1) / util;
    if (n > d.bloques_libres) return false;
    a.bloques.clear();
    int prev = -1;
    for (int i = 0; i < d.total_bloques && static_cast<long long>(a.bloques.size()) < n; i++) {
        if (d.bloques[i].ocupado) continue;
        d.bloques[i].ocupado = true;
        d.bloques[i].id_archivo = a.id;
        if (prev >= 0) d.bloques[prev].siguiente = i;
        else a.bloque_inicio = i;
        prev = i;
        a.bloques.push_back(i);
    }
    a.cantidad_bloques_datos = static_cast<int>(n);
    d.bloques_libres -= static_cast<int>(n);
    return true;
}

void liberar_enlazada(Disco& d, const Archivo& a) { liberar_bloques(d, a); }

// recorre la cadena desde el inicio. costo = bloque_logico + 1 accesos
int acceder_enlazada(const Disco& d, const Archivo& a, int bl, int& accesos) {
    accesos = 0;
    if (bl < 0 || bl >= a.cantidad_bloques_datos) return -1;
    int cur = a.bloque_inicio;
    accesos = 1;
    for (int i = 0; i < bl; i++) {
        cur = d.bloques[cur].siguiente;
        accesos++;
    }
    return cur;
}
