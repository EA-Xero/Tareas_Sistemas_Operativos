#include "simulacion.hpp"
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <random>
#include <thread>
#include "asignacion.hpp"
#include "disco.hpp"

using namespace std;

// DISCLAIMER: uso muchisimos operadores ternarios porque me gustan y ocupan menos espacio en el vscode (el monitor de mi vm es chiquitito)
// asi que ojala recuerdes como funcionan, y sino, es simplemente un if-else anidado en una sola linea 
namespace {

// accion segun mecanismo
bool asignar(Mecanismo m, Disco& d, Archivo& a) {
    if (m == Mecanismo::CONTIGUA) return asignar_contigua(d, a);
    if (m == Mecanismo::ENLAZADA) return asignar_enlazada(d, a);
    return asignar_indexada(d, a);
}

void liberar(Mecanismo m, Disco& d, const Archivo& a) {
    if (m == Mecanismo::CONTIGUA) liberar_contigua(d, a);
    else if (m == Mecanismo::ENLAZADA) liberar_enlazada(d, a);
    else liberar_indexada(d, a);
}

int acceder(Mecanismo m, const Disco& d, const Archivo& a, int bl, int& acc) {
    if (m == Mecanismo::CONTIGUA) return acceder_contigua(a, bl, acc);
    if (m == Mecanismo::ENLAZADA) return acceder_enlazada(d, a, bl, acc);
    return acceder_indexada(d, a, bl, acc);
}

const char* nombre_mecanismo(Mecanismo m) {
    return m == Mecanismo::CONTIGUA ? "contigua" : m == Mecanismo::ENLAZADA ? "enlazada" : "indexada";
}

// posicion en KB dentro del archivo -> bloque logico de datos
int bloque_logico(Mecanismo m, const Disco& d, int pos_kb) {
    if (m == Mecanismo::ENLAZADA)
        return static_cast<int>(static_cast<long long>(pos_kb) * 1024 / payload_enlazada(d.tam_bloque_kb));
    return pos_kb / d.tam_bloque_kb;
}

// fragmentacion interna (KB) -> espacio de datos asignado que el archivo no usa realmente
double kb_internos(Mecanismo m, const Disco& d, const Archivo& a) {
    double asignado = m == Mecanismo::ENLAZADA
                          ? a.cantidad_bloques_datos * payload_enlazada(d.tam_bloque_kb) / 1024.0
                          : static_cast<double>(a.cantidad_bloques_datos) * d.tam_bloque_kb;
    return asignado - a.tam_kb;
}

// bloques de overhead (indices) de un archivo
int overhead(const Archivo& a) { return static_cast<int>(a.bloques.size()) - a.cantidad_bloques_datos; }

// verifica coherencia. contador de libres, propiedad de bloques y ausencia de solapamientos
bool verificar_integridad(const Disco& d) {
    int ocupados = 0;
    for (const Bloque& b : d.bloques) ocupados += b.ocupado;
    if (ocupados != d.total_bloques - d.bloques_libres) return false;
    long long registrados = 0;
    for (const Archivo& a : d.archivos) {
        for (int b : a.bloques) {
            if (b < 0 || b >= d.total_bloques || !d.bloques[b].ocupado || d.bloques[b].id_archivo != a.id)
                return false;
        }
        registrados += static_cast<long long>(a.bloques.size());
    }
    return registrados == ocupados;
}

void linea_estado(const Disco& d) {
    cout << "   [disco: " << obtener_bloques_ocupados(d) << "/" << d.total_bloques
         << " bloques ocupados | frag. externa: " << fixed << setprecision(2)
         << calcular_fragmentacion_externa(d) << "% | mayor hueco: " << mayor_hueco_contiguo(d)
         << " bloques]\n";
}

// mapa visual ('.' libre, '#' datos, 'I' indice [solo si el disco es chico] )
void imprimir_mapa(const Disco& d) {
    if (d.total_bloques > 4096) return;
    cout << "\nMapa del disco ('.' libre, '#' datos, 'I' indice):\n";
    for (int i = 0; i < d.total_bloques; i++) {
        const Bloque& b = d.bloques[i];
        cout << (!b.ocupado ? '.' : (b.es_indice ? 'I' : '#')); // operadores ternarios anidados, me encantan pq casi nunca los puedo usar por claridad visual
        if ((i + 1) % 64 == 0 || i + 1 == d.total_bloques) cout << "\n";
    }
}

}  // namespace

void ejecutar_simulacion(Disco& disco, const Configuracion& cfg) {
    // opciones por entorno
    int tick_ms = 1000;
    if (const char* e = getenv("SIM_TICK_MS")) tick_ms = max(0, atoi(e));
    bool quiet = getenv("SIM_QUIET") && atoi(getenv("SIM_QUIET")) != 0;
    unsigned semilla = random_device{}();
    if (const char* e = getenv("SIM_SEED")) semilla = static_cast<unsigned>(strtoul(e, nullptr, 10));

    mt19937 rng{semilla};
    uniform_int_distribution<int> dist_tam(cfg.min_archivo_kb, cfg.max_archivo_kb);
    Estadisticas est;
    int sig_id = 1;
    int acc_min = 0, acc_max = 0;
    string motivo;

    cout << "Simulacion [" << nombre_mecanismo(cfg.mecanismo) << "] semilla=" << semilla
         << " tick=" << tick_ms << "ms\n";

    for (int t = 1;; t++) {
        if (tick_ms > 0) this_thread::sleep_for(chrono::milliseconds(tick_ms));

        // creacion cada 2 s
        if (t % 2 == 0) {
            Archivo a;
            a.id = sig_id;
            a.nombre = "archivo_" + to_string(sig_id);
            a.tam_kb = dist_tam(rng);
            if (!asignar(cfg.mecanismo, disco, a)) {
                int req = (a.tam_kb + disco.tam_bloque_kb - 1) / disco.tam_bloque_kb;
                cout << "[t=" << t << "s] No se pudo crear " << a.nombre << " (" << a.tam_kb << " KB, ~"
                     << req << " bloques, libres: " << disco.bloques_libres << "). ";
                // En contigua: hay bloques libres suficientes en total pero no seguidos
                if (cfg.mecanismo == Mecanismo::CONTIGUA && disco.bloques_libres >= req)
                    motivo = "fragmentacion externa impide asignacion contigua";
                else
                    motivo = "espacio insuficiente en disco";
                cout << "Motivo: " << motivo << ".\n";
                break;
            }
            sig_id++;
            est.archivos_creados++;
            disco.archivos.push_back(a);
            if (!quiet) {
                cout << "[t=" << t << "s] CREA " << a.nombre << " (" << a.tam_kb << " KB) -> "
                     << a.bloques.size() << " bloques usados";
                if (overhead(a) > 0) cout << " (" << overhead(a) << " de indice)";
                cout << ", inicio en bloque " << a.bloques.front() << "\n";
                linea_estado(disco);
            }
        }

        // eliminacion y acceso cada 5 s desde los 30 s
        if (t >= 30 && (t - 30) % 5 == 0) {
            if (!disco.archivos.empty()) {
                size_t i = uniform_int_distribution<size_t>(0, disco.archivos.size() - 1)(rng);
                liberar(cfg.mecanismo, disco, disco.archivos[i]);
                if (!quiet)
                    cout << "[t=" << t << "s] ELIMINA " << disco.archivos[i].nombre << " ("
                         << disco.archivos[i].bloques.size() << " bloques liberados)\n";
                disco.archivos.erase(disco.archivos.begin() + static_cast<long>(i));
                est.archivos_eliminados++;
                if (!quiet) linea_estado(disco);
            }
            if (!disco.archivos.empty()) {
                size_t i = uniform_int_distribution<size_t>(0, disco.archivos.size() - 1)(rng);
                const Archivo& a = disco.archivos[i];
                int pos = uniform_int_distribution<int>(0, a.tam_kb - 1)(rng);
                int bl = bloque_logico(cfg.mecanismo, disco, pos);
                int acc = 0;
                int fisico = acceder(cfg.mecanismo, disco, a, bl, acc);
                cout << "[t=" << t << "s] ACCESO " << a.nombre << ": posicion logica " << pos
                     << " KB (bloque logico " << bl << ") -> bloque fisico " << fisico << ", " << acc
                     << " accesos\n";
                if (fisico >= 0) {
                    est.total_accesos += acc;
                    acc_min = est.cantidad_consultas == 0 ? acc : min(acc_min, acc);
                    acc_max = max(acc_max, acc);
                    est.cantidad_consultas++;
                }
            }
        }
    }

    // Resumen final
    int ocupados = obtener_bloques_ocupados(disco);
    long long overhead_total = 0;
    double interna_kb = 0, datos_kb = 0;
    for (const Archivo& a : disco.archivos) {
        overhead_total += overhead(a);
        interna_kb += kb_internos(cfg.mecanismo, disco, a);
        datos_kb += a.tam_kb;
    }

    cout << "\n===== ESTADISTICAS FINALES (" << nombre_mecanismo(cfg.mecanismo) << ") =====\n"
         << "Motivo de termino: " << motivo << "\n"
         << "Tiempo simulado: hasta el evento final\n"
         << "Utilizacion del disco: " << fixed << setprecision(2)
         << 100.0 * ocupados / disco.total_bloques << "% (" << ocupados << "/" << disco.total_bloques
         << " bloques)\n"
         << "Archivos creados: " << est.archivos_creados << "\n"
         << "Archivos eliminados: " << est.archivos_eliminados << "\n"
         << "Archivos activos: " << disco.archivos.size() << " (" << datos_kb << " KB de datos)\n"
         << "Bloques de overhead (indices): " << overhead_total << "\n"
         << "Fragmentacion interna: " << interna_kb << " KB\n"
         << "Fragmentacion externa final: " << calcular_fragmentacion_externa(disco) << "% (mayor hueco: "
         << mayor_hueco_contiguo(disco) << " de " << disco.bloques_libres << " bloques libres)\n"
         << "Consultas de acceso: " << est.cantidad_consultas << "\n"
         << "Promedio de accesos por consulta: "
         << (est.cantidad_consultas ? static_cast<double>(est.total_accesos) / est.cantidad_consultas : 0.0)
         << " (min " << acc_min << ", max " << acc_max << ")\n"
         << "Integridad del disco: " << (verificar_integridad(disco) ? "OK" : "ERROR") << "\n";
    imprimir_mapa(disco);
}
// de nada por la simulacion king pete