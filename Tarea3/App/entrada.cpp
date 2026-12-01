#include "entrada.hpp"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>

// namespace para utilizar libreria estandar
// menos mal pq odio tener que poner std::
using namespace std;

namespace {

// Transforma un string completo a minusculas (NO VALIDA QUE NO SEA VACIO O ESTE CON PUROS ESPACIOS)
string a_minusculas(string texto) {
    // De la libreria estandar, recorre un string y ejecuta una operacion caracter por caracter (en este caso pasa a minusculas)
    transform(texto.begin(), texto.end(), texto.begin(),
            // Funcion sin nombre (lambda), toma una letra y la convierte en un caracter sin representacion de signo
              [](unsigned char c) { return tolower(c); });
    return texto;
}

// Lee los parametros y detecta que mecanismo de memoria se utilizara
bool parsear_mecanismo(const string& texto, Mecanismo& mec) {
    string m = a_minusculas(texto);
    if (m == "contigua") {
        mec = Mecanismo::CONTIGUA;
        return true;
    }
    if (m == "enlazada") {
        mec = Mecanismo::ENLAZADA;
        return true;
    }
    if (m == "indexada") {
        mec = Mecanismo::INDEXADA;
        return true;
    }
    return false;
}

// Valida que las variables esten bien parametrizadas, como ejemplo tamaño_bloque <= tamaño_disco
bool validar_configuracion(const Configuracion& cfg) {
    if (cfg.tam_disco_mb <= 0) {
        cerr << "Error: El tamano del disco debe ser mayor a 0 MB.\n";
        return false;
    }
    if (cfg.tam_bloque_kb <= 0) {
        cerr << "Error: El tamano de bloque debe ser mayor a 0 KB.\n";
        return false;
    }

    // Edge case donde el usuario (nosotros) coloquemos un numero muy alto de espacio y, al multiplicar por 1024, 
    // ocasionemos un overflow (si, ese mismo que nos esta matando en arquitectura), 
    // basicamente esta tranformando un int de 32 bits a uno de 64 bits
    long long disco_kb = static_cast<long long>(cfg.tam_disco_mb) * 1024;
    if (cfg.tam_bloque_kb > disco_kb) {
        cerr << "Error: El tamano de bloque no puede superar el tamano del disco.\n";
        return false;
    }
    if (cfg.min_archivo_kb <= 0 || cfg.max_archivo_kb < cfg.min_archivo_kb) {
        cerr << "Error: Rango de tamano de archivos invalido (debe cumplir 0 < min <= max).\n";
        return false;
    }
    if (cfg.max_archivo_kb > disco_kb) {
        cerr << "Error: El tamano maximo de archivo supera la capacidad total del disco.\n";
        return false;
    }
    return true;
}

} /* namespace anonimo (es como el normal de std, pero esta vez no se le coloca un nombre, se utilza para que estas 
funciones que son auxiliares no choquen con otras que se creen en el futuro en otros modulos, es algo parecido a
hacer una variable de clase privada)

gracias ya lo sabia si yo lo explique wejejeje */

// Leemos la configuracion, detectamos mecanismos y parametros
bool leer_configuracion(int argc, char* argv[], Configuracion& cfg) {
    string mec_str;

    // Asignacion de parametros por terminal de una sola vez
    if (argc == 6) {
        try {
            cfg.tam_disco_mb = stoi(argv[1]);
            cfg.tam_bloque_kb = stoi(argv[2]);
            mec_str = argv[3];
            cfg.min_archivo_kb = stoi(argv[4]);
            cfg.max_archivo_kb = stoi(argv[5]);
        } catch (...) {
            cerr << "Error: Los parametros numericos deben ser enteros validos.\n";
            return false;
        }
    } else if (argc == 1)
    // Asignacion de parametros por terminal de uno en uno
    {
        cout << "Tamano del disco (MB): ";
        if (!(cin >> cfg.tam_disco_mb)) return false;

        cout << "Tamano de cada bloque (KB): ";
        if (!(cin >> cfg.tam_bloque_kb)) return false;

        cout << "Mecanismo de asignacion (contigua / enlazada / indexada): ";
        if (!(cin >> mec_str)) return false;

        cout << "Tamano minimo de archivo (KB): ";
        if (!(cin >> cfg.min_archivo_kb)) return false;

        cout << "Tamano maximo de archivo (KB): ";
        if (!(cin >> cfg.max_archivo_kb)) return false;
    } else
    // Indica forma de uso, escriba bien el ejecutar pe :V
    {
        cerr << "Uso: " << argv[0]
             << " <disco_mb> <bloque_kb> <contigua|enlazada|indexada> <min_kb> <max_kb>\n";
        return false;
    }

    // Si no se coloca un mecanismo valido (de los que estan configurados), exit
    if (!parsear_mecanismo(mec_str, cfg.mecanismo)) {
        cerr << "Error: Mecanismo invalido. Use: contigua, enlazada o indexada.\n";
        return false;
    }

    return validar_configuracion(cfg);
}