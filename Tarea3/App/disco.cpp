#include "disco.hpp"

using namespace std;

// utiliza la definicion de la clase para crear un disco segun la configuracion suministrada
void inicializar_disco(Disco& disco, const Configuracion& cfg) {
    disco.tam_bloque_kb = cfg.tam_bloque_kb;
    disco.total_bloques = (cfg.tam_disco_mb * 1024) / cfg.tam_bloque_kb;
    disco.bloques_libres = disco.total_bloques;
    disco.bloques.assign(disco.total_bloques, Bloque{});
    disco.archivos.clear();
}

// mira cuantos bloques de los totales estan ocupados
int obtener_bloques_ocupados(const Disco& disco) {
    return disco.total_bloques - disco.bloques_libres;
}

// fragmentacion externa (en porcentaje): espacio libre que no forma parte del mayor hueco contiguo
double calcular_fragmentacion_externa(const Disco& disco) {
    if (disco.bloques_libres == 0) return 0.0;
    return 100.0 * (1.0 - static_cast<double>(mayor_hueco_contiguo(disco)) / disco.bloques_libres);
}

// busca el mayor hueco libre contiguo (en bloques)
int mayor_hueco_contiguo(const Disco& disco) {
    int mejor = 0, racha = 0;
    for (const Bloque& b : disco.bloques) {
        racha = b.ocupado ? 0 : racha + 1;
        if (racha > mejor) mejor = racha;
    }
    return mejor;
}
