#include "asignacion.hpp"

// Bloques indice encadenados entre si (cada uno apunta a hasta ppi bloques de datos)
bool asignar_indexada(Disco& d, Archivo& a) {
    int ppi = punteros_por_indice(d.tam_bloque_kb);
    int n = (a.tam_kb + d.tam_bloque_kb - 1) / d.tam_bloque_kb;
    if (ppi <= 0 || n <= 0) return false;
    int m = (n + ppi - 1) / ppi;
    if (n + m > d.bloques_libres) return false;
    a.bloques.clear();
    for (int i = 0; i < d.total_bloques && static_cast<int>(a.bloques.size()) < n + m; i++) {
        if (d.bloques[i].ocupado) continue;
        d.bloques[i].ocupado = true;
        d.bloques[i].id_archivo = a.id;
        a.bloques.push_back(i);
    }
    // primeros m bloques = indices, el resto = datos
    for (int k = 0; k < m; k++) {
        Bloque& idx = d.bloques[a.bloques[k]];
        idx.es_indice = true;
        if (k + 1 < m) idx.siguiente = a.bloques[k + 1];
        for (int j = k * ppi; j < n && j < (k + 1) * ppi; j++) idx.punteros.push_back(a.bloques[m + j]);
    }
    a.bloque_indice = a.bloques[0];
    a.cantidad_bloques_datos = n;
    d.bloques_libres -= n + m;
    return true;
}

void liberar_indexada(Disco& d, const Archivo& a) { liberar_bloques(d, a); }

// costo = bloques indice recorridos + 1 acceso al bloque de datos
int acceder_indexada(const Disco& d, const Archivo& a, int bl, int& accesos) {
    accesos = 0;
    if (bl < 0 || bl >= a.cantidad_bloques_datos) return -1;
    int ppi = punteros_por_indice(d.tam_bloque_kb);
    int idx = a.bloque_indice;
    accesos = 1;
    for (int k = 0; k < bl / ppi; k++) {
        idx = d.bloques[idx].siguiente;
        accesos++;
    }
    accesos++;
    return d.bloques[idx].punteros[bl % ppi];
}
