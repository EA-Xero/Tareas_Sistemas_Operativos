#include "disco.hpp"

using namespace std;

// Utiliza la definicion de la clase para crear un disco segun la configuracion suministrada
void inicializar_disco(Disco& disco, const Configuracion& cfg) {
    disco.tam_bloque_kb = cfg.tam_bloque_kb;
    disco.total_bloques = (cfg.tam_disco_mb * 1024) / cfg.tam_bloque_kb;
    disco.bloques_libres = disco.total_bloques;
    disco.bloques.assign(disco.total_bloques, Bloque{});
    disco.archivos.clear();
}

// Mira cuantos bloques de los totales estan ocupados
int obtener_bloques_ocupados(const Disco& disco) {
    return disco.total_bloques - disco.bloques_libres;
}

// Calcula cuanto espacio que sin asignacion pero de forma descontinua
double calcular_fragmentacion_externa(const Disco&) {
    return 0.0;
}

// busca el mayor hueco con espacio (forma contigua)
int mayor_hueco_contiguo(const Disco&) {
    return 0;
}