# Tareas de Sistemas Operativos (2026)

**Universidad:** Universidad Diego Portales — Escuela de Informática y Telecomunicaciones  
**Asignatura:** Sistemas Operativos  

**Integrantes:**
- **Eduardo Alarcón**
- **Oscar Rodriguez**
---

## 1. Propósito del Repositorio

Este repositorio recopila las tres tareas prácticas desarrolladas durante el semestre en la asignatura de **Sistemas Operativos**, todas implementadas en **C++17** sobre entorno **UNIX/Linux** bajo compilación estricta (`-Wall -Wextra -std=c++17 -lpthread`).

El recorrido abarca de manera progresiva la administración de procesos y comunicación entre ellos, la concurrencia con hilos y sincronización POSIX, y finalmente la gestión del almacenamiento secundario. Cada carpeta cuenta con su propio `README.md` con el detalle técnico, compilación y ejemplos de ejecución específicos.

```text
Tareas_Sistemas_Operativos/
├── README.md        # Documentación general del repositorio (este archivo)
├── Tarea1/          # Planificador Dieciochero (Procesos, Pipes y Señales)
├── Tarea2/          # Torneo de Komikan Concurrente (Hilos, Mutex, Semáforos y Señales)
└── Tarea3/          # Simulador de Almacenamiento Secundario (Contigua, Enlazada e Indexada)
```

---

## 2. Resumen de Cada Tarea

### [Tarea 1: Planificador Dieciochero](./Tarea1/App/readme.md)
Consistió en construir un orquestador de actividades con dependencias (modeladas como un Grafo Acíclico Dirigido) ejecutadas como procesos independientes, respetando un límite máximo de concurrencia $K$ y sin utilizar hilos.

- **Decisiones clave:** Se optó por un proceso coordinador único que gestiona el ciclo de vida de los hijos (`fork` y `waitpid` bloqueante para evitar espera activa) y utiliza pares de tuberías (`pipe`) para pasar insumos y recoger resultados. También se implementó propagación de fallos en cascada para no detener ramas independientes ante un error.

### [Tarea 2: Torneo de Komikan Concurrente](./Tarea2/Readme.md)
Se desarrolló un servidor de partidas simultáneas en tiempo real del juego tradicional *Komikan* (1 Puma contra 12 Perros), capaz de gestionar múltiples mesas, emparejar jugadores concurrentes e inyectar fallos controlados.

- **Decisiones clave:** Para evitar bloqueos huérfanos y cumplir con el uso estricto de primitivas POSIX, se crearon envoltorios RAII (`MutexPosix` y `GuardPosix`) sobre `pthread_mutex_t`. Además, se utilizó un semáforo contador para limitar las mesas activas y un hilo dedicado con `sigwait` para atender `SIGINT` (`Ctrl+C`) y cerrar el servidor limpiamente.

### [Tarea 3: Simulador de Asignación de Almacenamiento Secundario](./Tarea3/README.md)
Se implementó un simulador de disco lógico dividido en bloques para comparar en tiempo real tres políticas de asignación de archivos: **Contigua (First-Fit)**, **Enlazada** e **Indexada**, midiendo utilización, fragmentación y costo de acceso.

- **Decisiones clave:** Se separó completamente la lógica de cada mecanismo en archivos independientes compartiendo un contrato de estructuras común (`estructuras.hpp`), contemplando el *overhead* real de punteros (4 bytes) y bloques índice dedicados. Se incorporó además un mapa visual del disco y pruebas automatizadas mediante `Makefile` y **Valgrind**.

---

## 3. Planificación y Distribución de Responsabilidades

A medida que avanzó el semestre, el equipo fue refinando su metodología de trabajo hasta consolidar un flujo basado en **fases modulares** y **ramas independientes en Git (`feature branches`)**. Antes de programar cada etapa, se acordaban las estructuras de datos y cabeceras compartidas en `main` para trabajar en paralelo sin bloquear al otro integrante ni generar conflictos al hacer `merge`.

| Entrega | Eduardo Alarcón | Oscar Rodriguez |
| :--- | :--- | :--- |
| **Tarea 1** | Lectura y validación del archivo `plan.txt`, construcción del grafo de dependencias y propagación de fallos en cascada. | Ciclo coordinador (`fork`/`waitpid`), protocolo de comunicación por tuberías (`pipes`), control del límite $K$ y manejo de `SIGINT`. |
| **Tarea 2** | Primitivas POSIX con patrón RAII (`Sync.hpp`), emparejamiento de clientes (*Matchmaker*), manejo determinista de señales (`sigwait`) y lectura de configuración. | Lógica del tablero, hilos de piezas (Puma y Perros), hilo árbitro verificador de invariantes, inyección de fallos y generación de logs por mesa. |
| **Tarea 3** | Validación de parámetros, modelo lógico del disco, cálculo de fragmentación externa, asignación **Indexada** y reporte de estadísticas finales. | Asignación **Contigua** (*First-Fit*), asignación **Enlazada** (cálculo de *overhead* de punteros), motor temporal de eventos y verificación con Valgrind. |

---

## 4. Dificultades Encontradas y Cómo se Resolvieron

- **Cierre de descriptores y procesos huérfanos (Tarea 1):** Al trabajar con múltiples tuberías y procesos hijos, olvidar cerrar un extremo de escritura provocaba bloqueos indefinidos al leer. Se resolvió estandarizando el cierre inmediato de los extremos no utilizados tras cada `fork` y registrando los PIDs activos para limpiarlos con `SIGKILL` y `waitpid` ante una interrupción.
  
- **Condiciones de carrera y cierre seguro de hilos (Tarea 2):** Coordinar 12 hilos de perros, 1 puma y un juez sobre un mismo tablero generaba inconsistencias iniciales. Se solucionó aplicando exclusión mutua fina por mesa, asignando identidades fijas por pieza y bloqueando `SIGINT` globalmente para delegar el apagado ordenado a un único hilo.

- **Coordinación en paralelo y verificación de memoria (Tarea 3):** Para evitar que una tarea dependiera de que el otro integrante terminara su fase, se adoptó un esquema estricto de ramas por subtarea y un `Makefile` con pruebas de borde (`make test`). Asimismo, el uso de `valgrind --leak-check=full` permitió comprobar que el programa finalizara con 0 bytes perdidos y 0 errores de acceso a memoria.

---

## 5. Conclusiones

El desarrollo de estas tres tareas permitió llevar a la práctica conceptos que usualmente se estudian solo a nivel teórico:

1. **Control de recursos del SO:** Comprender en carne propia la diferencia de costo y aislamiento entre procesos con memoria separada (`fork`/`pipe`) frente a hilos con memoria compartida (`pthread`/semáforos).
   
2. **Importancia de la sincronización y limpieza:** En programación de sistemas, un programa no está terminado solo porque "funciona" en el caso feliz; debe manejar señales externas, entradas mal formadas, fallos parciales y liberar cada recurso reservado.

3. **Trabajo colaborativo estructurado:** Dividir la arquitectura en módulos desacoplados con interfaces claras desde el inicio redujo drásticamente los errores de integración y permitió mantener un historial limpio y verificable en GitHub.