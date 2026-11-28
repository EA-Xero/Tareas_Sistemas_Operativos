# Tarea 3 - Simulador de Asignación de Almacenamiento Secundario

## Requisitos de Entorno y Compilación
- **Entorno:** UNIX / Linux.
- **Compilación en C++:** `g++ -Wall -Wextra -std=c++17 -lpthread -o simulador main.cpp`
- **Entregables:** Código fuente en repositorio GitHub (commits de ambos integrantes), `README.md` final de uso/diseño y video explicativo de máximo 12 minutos.

---

## Plan de Trabajo por Fases

### Fase 0:
- [ ] Incializaciónes de archivos raiz para programación paralela, archivos main, estructuras de datos, este readme y consideraciones

### Fase 1: Configuración Base, Entrada de Datos y Estructura del Disco
- [ ] **Eduardo Alarcón:** Implementar lectura y validación de parámetros de entrada (tamaño de disco en MB, tamaño de bloque en KB, mecanismo de asignación, rango de tamaño de archivos `[min, max]`).

- [ ] **Eduardo Alarcón:** Diseñar e implementar la representación lógica del disco (cálculo total de bloques, arreglo/mapa de bloques libres y ocupados, estructura de metadatos de archivos).

- [ ] **Verificación Fase 1:** Compilar sin warnings (`-Wall -Wextra`) y probar rechazo de entradas inválidas.

---

### Fase 2: Asignación Contigua y Fragmentación Externa
- [ ] **Oscar Rodriguez:** Implementar algoritmo de búsqueda y asignación contigua (ejemplo: First-Fit y función de liberación de bloques al eliminar un archivo).

- [ ] **Eduardo Alarcón:** Implementar cálculo de fragmentación externa y traducción de dirección lógica a física (costo fijo = 1 acceso).

- [ ] **Verificación Fase 2:** Probar creación/eliminación manual verificando detección de fragmentación externa cuando hay bloques libres totales pero no contiguos.

---

### Fase 3: Asignación Enlazada e Indexada
- [ ] **Oscar Rodriguez (Asignación Enlazada):**
  - [ ] Calcular cantidad de bloques requeridos descontando el tamaño del puntero por bloque.
  - [ ] Implementar asignación de bloques dispersos, encadenamiento y liberación.
  - [ ] Implementar recorrido lógico a físico registrando la cantidad de accesos realizados.

- [ ] **Eduardo Alarcón (Asignación Indexada):**
  - [ ] Reservar bloque(s) índice por archivo según cantidad de punteros que caben por bloque.
  - [ ] Implementar asignación de bloques de datos, registro en tabla índice y liberación completa.
  - [ ] Implementar traducción lógica a físico registrando los accesos a bloque índice + bloque de datos.
        
- [ ] **Verificación Fase 3:** Validar conteo exacto de bloques ocupados (datos + overhead de punteros/índices) y costo de acceso en ambos modos.

---

### Fase 4: Motor de Simulación Temporal y Estadísticas
- [ ] **Oscar Rodriguez:** Implementar temporización / hilos de eventos periódicos:
  - [ ] Creación de archivo aleatorio dentro del rango cada 2 segundos.
  - [ ] A partir de los 30 segundos, eliminación de un archivo activo aleatorio cada 5 segundos.
  - [ ] A partir de los 30 segundos, acceso a posición lógica aleatoria de un archivo activo cada 5 segundos (imprimiendo posición lógica, bloque físico y cantidad de accesos).

- [ ] **Eduardo Alarcón:** Implementar condición de término y resumen final:
  - [ ] Detener simulación cuando no haya espacio suficiente o la fragmentación externa impida asignar en modo contiguo.
  - [ ] Calcular e imprimir estadísticas finales: utilización del disco, archivos creados, archivos eliminados, fragmentación externa final y promedio de accesos a bloques.

- [ ] **Verificación Fase 4:** Ejecutar simulaciones completas hasta el llenado/fragmentación del disco en los 3 modos.

---

### Fase 5: Pruebas Finales, Documentación y Video
- [ ] **Oscar Rodriguez:**
  - [ ] Realizar pruebas de borde en entorno UNIX (discos pequeños, bloques grandes, archivos mínimos/máximos) y revisar fugas de memoria (`valgrind`).
  - [ ] Redactar el `README.md` definitivo con instrucciones de compilación, ejecución, parámetros y decisiones de diseño.
        
- [ ] **Eduardo Alarcón:**
  - [ ] Preparar casos de demostración para asignación contigua, enlazada e indexada.
  - [ ] Grabar y revisar el video explicativo y demostrativo (duración máxima 12 minutos, audio y texto legibles).
        
- [ ] **Revisión Pre-Entrega:** Verificar que todos los commits de ambos integrantes estén en GitHub y subir enlaces de repositorio y video a Canvas.
  - [ ] Nota / Idea adicional: 

---
### Planificacion de Directorio
```
Tarea3/
├── README.md (Explicacion sobre lo que se hizo, de que trata la tarea y como es la ejecucion y compilacion)
├── Makefile (Archivo encargado de la compilacion y limpieza)
├── out/ (carpeta que saldra de ejecutar el makefile, llevara los binarios que ejecutaran el programa y todo lo demas)
├── App/
    ├── planificacion_de_desarrollo.md (este archivo)          
    ├── estructuras.hpp    (structs y enums compartidos por ambos)
    ├── entrada.hpp / entrada.cpp
    ├── disco.hpp / disco.cpp
    ├── asignacion.hpp
    ├── contigua.cpp
    ├── enlazada.cpp
    ├── indexada.cpp
    ├── simulacion.hpp / simulacion.cpp
    └── main.cpp
```

## Ideas y Pendientes Generales
- [ ] Video de 12 minutos explicando caracteristicas y funcionamiento del programa
- [ ] Pruebas de estres exhaustivas
- [ ] Utilización del gitflow sin problemas (vamos aprendiendo)