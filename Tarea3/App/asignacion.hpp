#ifndef ASIGNACION_HPP
#define ASIGNACION_HPP

#include "estructuras.hpp"

// Contigua (Oscar)
bool asignar_contigua(Disco& disco, Archivo& archivo);
void liberar_contigua(Disco& disco, const Archivo& archivo);
int acceder_contigua(const Archivo& archivo, int bloque_logico, int& accesos);

// Enlazada (Oscar)
bool asignar_enlazada(Disco& disco, Archivo& archivo);
void liberar_enlazada(Disco& disco, const Archivo& archivo);
int acceder_enlazada(const Disco& disco, const Archivo& archivo, int bloque_logico, int& accesos);

// Indexada (Eduardo)
bool asignar_indexada(Disco& disco, Archivo& archivo);
void liberar_indexada(Disco& disco, const Archivo& archivo);
int acceder_indexada(const Disco& disco, const Archivo& archivo, int bloque_logico, int& accesos);

#endif