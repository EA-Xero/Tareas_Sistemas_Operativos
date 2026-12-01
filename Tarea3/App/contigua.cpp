#include "asignacion.hpp"

// first-fit: primer hueco contiguo de tamano suficiente
bool asignar_contigua(Disco& d, Archivo& a) {
    int n = (a.tam_kb + d.tam_bloque_kb - 1) / d.tam_bloque_kb;
    if (n <= 0 || n > d.bloques_libres) return false;
    int racha = 0;
    for (int i = 0; i < d.total_bloques; i++) {
        racha = d.bloques[i].ocupado ? 0 : racha + 1;
        if (racha == n) {
            int ini = i - n + 1;
            a.bloques.clear();
            for (int j = ini; j <= i; j++) {
                d.bloques[j].ocupado = true;
                d.bloques[j].id_archivo = a.id;
                a.bloques.push_back(j);
            }
            a.bloque_inicio = ini;
            a.cantidad_bloques_datos = n;
            d.bloques_libres -= n;
            return true;
        }
    }
    return false;
}

void liberar_contigua(Disco& d, const Archivo& a) { liberar_bloques(d, a); }

// direccion fisica = inicio + logico (1 acceso)
int acceder_contigua(const Archivo& a, int bl, int& accesos) {
    accesos = 0;
    if (bl < 0 || bl >= a.cantidad_bloques_datos) return -1;
    accesos = 1;
    return a.bloque_inicio + bl;
}
