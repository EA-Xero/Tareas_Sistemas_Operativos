#ifndef ASIGNACION_HPP
#define ASIGNACION_HPP

#include "estructuras.hpp"

// Contigua
bool asignar_contigua(Disco& disco, Archivo& archivo);
void liberar_contigua(Disco& disco, const Archivo& archivo);
int acceder_contigua(const Archivo& archivo, int bloque_logico, int& accesos);

// Enlazada
bool asignar_enlazada(Disco& disco, Archivo& archivo);
void liberar_enlazada(Disco& disco, const Archivo& archivo);
int acceder_enlazada(const Disco& disco, const Archivo& archivo, int bloque_logico, int& accesos);

// Indexada
bool asignar_indexada(Disco& disco, Archivo& archivo);
void liberar_indexada(Disco& disco, const Archivo& archivo);
int acceder_indexada(const Disco& disco, const Archivo& archivo, int bloque_logico, int& accesos);

// Bytes utiles de datos por bloque en enlazada (el puntero ocupa TAM_PUNTERO_BYTES)
inline int payload_enlazada(int bloque_kb) { return bloque_kb * 1024 - TAM_PUNTERO_BYTES; }

// Punteros a datos por bloque indice (1 slot reservado para encadenar al siguiente indice)
inline int punteros_por_indice(int bloque_kb) { return bloque_kb * 1024 / TAM_PUNTERO_BYTES - 1; }

// Libera todos los bloques registrados de un archivo (comun a los 3 mecanismos)
inline void liberar_bloques(Disco& d, const Archivo& a) {
    for (int b : a.bloques) {
        d.bloques[b] = Bloque{};
        d.bloques_libres++;
    }
}

#endif
