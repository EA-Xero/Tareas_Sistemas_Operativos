# Tarea 3 - Simulador de Asignación de Almacenamiento Secundario

**Asignatura:** Sistemas Operativos  
**Universidad:** Universidad Diego Portales — Escuela de Informática y Telecomunicaciones  
**Integrantes:**
- Eduardo Alarcón
- Oscar Rodriguez

---

## 1. Descripción General

Este proyecto implementa en **C++17** sobre entorno **UNIX/Linux** un simulador de gestión de almacenamiento secundario. Permite evaluar el comportamiento, aprovechamiento de espacio, fragmentación y costo de acceso de tres mecanismos clásicos de asignación de archivos en disco:

1. **Asignación Contigua**
2. **Asignación Enlazada**
3. **Asignación Indexada**

Durante la simulación, el disco virtual se divide lógicamente en bloques y se ejecutan eventos periódicos en tiempo real:
- **Cada 2 segundos:** Creación y asignación de un archivo con tamaño aleatorio dentro del rango `[min_kb, max_kb]`.
- **A partir de los 30 segundos (cada 5 segundos):** Eliminación aleatoria de un archivo activo y liberación de sus bloques.
- **A partir de los 30 segundos (cada 5 segundos):** Simulación de acceso a una posición lógica aleatoria de un archivo activo, reportando su bloque físico y la cantidad de accesos a disco requeridos.
- **Término:** La simulación finaliza automáticamente cuando no existen bloques libres suficientes para almacenar un nuevo archivo o cuando la fragmentación externa impide asignarlo en modo contiguo, desplegando un resumen estadístico y un mapa visual del disco.

---

## 2. Estructura del Proyecto

```text
Tarea3/
├── Makefile               # Automatizacion de compilacion, ejecucion y pruebas
├── README.md              # Documentacion del proyecto
├── out/                   # Directorio generado con archivos objeto (.o) y ejecutable
└── App/
    ├── estructuras.hpp    # Estructuras de datos compartidas (Disco, Archivo, Bloque, Configuracion)
    ├── entrada.hpp/.cpp   # Lectura y validacion de parametros de entrada
    ├── disco.hpp/.cpp     # Inicializacion logica del disco, calculo de huecos y fragmentacion
    ├── asignacion.hpp     # Declaracion de interfaces de asignacion, liberacion y acceso
    ├── contigua.cpp       # Implementacion de asignacion contigua (First-Fit)
    ├── enlazada.cpp       # Implementacion de asignacion enlazada con overhead de puntero
    ├── indexada.cpp       # Implementacion de asignacion indexada y bloques indice
    ├── simulacion.hpp/.cpp# Motor de eventos temporales, condicion de parada y estadisticas
    └── main.cpp           # Punto de entrada principal
```

---

## 3. Requisitos y Compilación

El código está desarrollado bajo el estándar **C++17** y utiliza bibliotecas estándar de UNIX/POSIX (`pthread`). Se compila de forma estricta con `-Wall -Wextra -std=c++17 -lpthread`.

### Comandos del `Makefile`

Desde la raíz del proyecto (`Tarea3/`), se disponen los siguientes comandos:

| Comando | Descripción |
| :--- | :--- |
| `make` | Compila todos los archivos fuente en `App/out/` y genera el binario `out/simulador`. |
| `make clean` | Elimina el directorio `out/` junto con los binarios y archivos objeto compilados. |
| `make run` | Compila el proyecto y ejecuta una simulación rápida por defecto (`10 MB`, bloques de `4 KB`, modo `contigua`, archivos de `8` a `64 KB`). |
| `make test` | Ejecuta una batería automatizada de pruebas unitarias y de borde para validar el manejo de entradas inválidas y casos límite. |

---

## 4. Ejecución del Simulador

El programa admite dos modalidades de ingreso de parámetros:

### A. Por argumentos en línea de comandos
```bash
./out/simulador <disco_mb> <bloque_kb> <mecanismo> <min_archivo_kb> <max_archivo_kb>
```

**Parámetros:**
- `<disco_mb>`: Tamaño total del disco en Megabytes (entero $> 0$).
- `<bloque_kb>`: Tamaño de cada bloque lógico en Kilobytes (entero $> 0$ y $\le$ tamaño total del disco).
- `<mecanismo>`: Política de asignación a simular (`contigua`, `enlazada` o `indexada`).
- `<min_archivo_kb>`: Tamaño mínimo posible para los archivos generados (en KB, $> 0$).
- `<max_archivo_kb>`: Tamaño máximo posible para los archivos generados (en KB, $\ge$ mínimo y $\le$ tamaño del disco).

**Ejemplos de ejecución por modo:**
```bash
# Modo Contigua (permite observar fragmentacion externa tras el segundo 30)
./out/simulador 4 16 contigua 16 128

# Modo Enlazada
./out/simulador 1 4 enlazada 8 32

# Modo Indexada
./out/simulador 1 4 indexada 8 64
```

### B. Modo interactivo (sin argumentos)
```bash
./out/simulador
```
El programa solicitará cada uno de los cinco parámetros paso a paso a través de la entrada estándar (`stdin`).

---

## 5. Decisiones de Diseño e Implementación

- **Representación lógica del disco:** El disco se modela mediante un arreglo de estructuras `Bloque` de tamaño $N = \lfloor \frac{\text{Disco (MB)} \times 1024}{\text{Bloque (KB)}} \rfloor$, manteniendo contadores directos de bloques libres y ocupados, además de un registro de archivos activos (`std::vector<Archivo>`).
- **Asignación Contigua (`contigua.cpp`):**
  - Se emplea la estrategia **First-Fit** (primer ajuste), asignando el primer segmento de bloques adyacentes libres que satisfaga el tamaño requerido.
  - **Costo de acceso:** Constante ($1$ acceso a disco), calculado directamente como $\text{bloque\_inicio} + \text{desplazamiento\_logico}$.
  - **Fragmentación externa:** Se calcula como $1 - \frac{\text{mayor hueco contiguo libre}}{\text{total de bloques libres}}$ cuando existen bloques libres en el disco.
- **Asignación Enlazada (`enlazada.cpp`):**
  - Se descuenta un overhead de **4 bytes** por bloque (`TAM_PUNTERO_BYTES = 4`) para almacenar la referencia al siguiente bloque de la cadena, reduciendo la capacidad útil de datos de cada bloque a $(\text{tam\_bloque\_kb} \times 1024) - 4$ bytes.
  - **Costo de acceso:** Lineal ($k + 1$ accesos para alcanzar el $k$-ésimo bloque lógico, recorriendo los punteros desde `bloque_inicio`).
- **Asignación Indexada (`indexada.cpp`):**
  - Cada archivo reserva bloques índice dedicados (marcados con `I` en el mapa final) capaces de almacenar hasta $\lfloor \frac{\text{tam\_bloque\_kb} \times 1024}{4} \rfloor$ punteros a bloques de datos. Si un archivo excede la capacidad de un único bloque índice, se encadenan bloques índice adicionales.
  - **Costo de acceso:** $2$ accesos en indexación simple ($1$ lectura al bloque índice + $1$ lectura al bloque de datos), incrementándose en $+1$ por cada salto de bloque índice encadenado.

---

## 6. Pruebas y Verificación de Calidad

### Pruebas Unitarias y de Borde (`make test`)
Mediante el objetivo `make test` del `Makefile` se automatizó la verificación de casos críticos sobre el módulo de configuración e inicialización del disco:
- **Validación de entradas erróneas:** Discos o bloques con tamaño cero o negativo, bloques mayores a la capacidad del disco, rangos de archivo invertidos (`min > max`), archivos mayores al tamaño total del disco, cadenas no numéricas y nombres de mecanismos inválidos.
- **Casos límite:** Discos de 1 solo bloque (`1 MB` con bloque de `1024 KB`), tamaños de bloque no potencia de dos (verificando truncamiento entero) y normalización de mayúsculas/minúsculas en el parámetro de mecanismo.

### Análisis de Memoria y Concurrencia con Valgrind
Para garantizar ausencia de fugas de memoria (*memory leaks*), accesos fuera de rango en los vectores de bloques y manejo seguro de recursos al finalizar la simulación, se ejecutó el binario bajo **Valgrind** (`memcheck`):

```bash
valgrind --leak-check=full ./out/simulador 1 16 enlazada 16 64
```

**Resultados obtenidos en el diagnóstico:**
- `in use at exit: 0 bytes in 0 blocks` (100% de las reservas dinámicas liberadas antes de salir).
- `ERROR SUMMARY: 0 errors from 0 contexts` (sin lecturas o escrituras inválidas ni uso de variables sin inicializar).