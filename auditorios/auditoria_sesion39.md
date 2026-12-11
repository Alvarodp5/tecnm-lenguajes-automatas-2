# Bitácora de Requerimientos y Auditoría IA — Sesión 39
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Auditoría de Rendimiento y Memoria  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot  
**Matrícula:** 24531397  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Inspección de tiempos y fugas de memoria  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
Durante el desarrollo manual de esta práctica, la principal dificultad fue calcular correctamente la cantidad de bloques de memoria necesarios para almacenar los objetos generados durante la compilación.

Identifiqué que la división entre números enteros elimina la parte decimal del resultado. Esto puede provocar que se calcule una cantidad insuficiente de bloques cuando los objetos no ocupan exactamente toda la memoria disponible.

Para resolver esta situación, utilicé el operador módulo % para identificar si existían bytes restantes y, cuando fuera necesario, incrementar la cantidad de bloques.

Otra dificultad fue controlar las reservas y liberaciones de memoria mediante una bitácora de eventos. Cada evento m representa una reserva de memoria, mientras que cada evento f representa una liberación.

Fue necesario mantener un contador que permitiera identificar cuántas reservas permanecían activas y detectar situaciones inconsistentes, como intentar liberar memoria cuando no existe ninguna reserva pendiente.

También consideré la posibilidad de desbordamientos durante la multiplicación del número de objetos por su tamaño. Para reducir este riesgo, utilicé variables de tipo long long y validaciones mediante INT_MAX.

Esta práctica me permitió comprender la importancia de administrar correctamente la memoria del compilador, evitar operaciones inválidas y detectar posibles fugas durante el procesamiento de programas.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Compilador sin memory leaks en Heap |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:

Estoy desarrollando el compilador Lenguajito
utilizando lenguaje C, GCC y Google Colab.

Actualmente estoy trabajando en la auditoria
de rendimiento y administracion de memoria
del compilador.

Necesito calcular la cantidad de bloques de
memoria utilizados y detectar las reservas
que permanecen activas al finalizar una
compilacion.

Rol:

Actua como ingeniero de software especializado
en compiladores, sistemas operativos,
administracion de memoria y optimizacion
de algoritmos.

Especificacion:

Respeta las firmas oficiales del archivo
api_sesion39.h:

int bloques_arena(int objetos, int tamano,
                  int bloque);

int fugas_en_log(const char *log);

Para bloques_arena():

1. Recibir la cantidad de objetos, el tamano
   individual y el tamano de cada bloque.

2. Calcular la cantidad total de bytes.

3. Utilizar long long para evitar
   desbordamientos durante la multiplicacion
   de enteros de 32 bits.

4. Redondear hacia arriba cuando exista
   memoria restante.

5. Retornar cero cuando no existan objetos.

6. Retornar -1 cuando la cantidad de objetos
   sea negativa o los tamanos sean invalidos.

7. Verificar que el resultado no supere
   INT_MAX.

Ejemplos:

bloques_arena(1000, 32, 4096) = 8
bloques_arena(10, 32, 1024) = 1
bloques_arena(0, 32, 4096) = 0

Para fugas_en_log():

1. Recibir una cadena de eventos separados
   por espacios.

2. Interpretar m como una reserva de memoria.

3. Interpretar f como una liberacion.

4. Incrementar el contador cuando se
   encuentre una reserva.

5. Disminuir el contador cuando se
   encuentre una liberacion.

6. Retornar -1 cuando se intente liberar
   memoria sin reservas activas.

7. Retornar -1 cuando se encuentre un
   token invalido.

8. Validar que el puntero no sea NULL.

9. Evitar desbordamientos del contador.

10. Utilizar una funcion auxiliar para
    procesar los eventos.

11. No utilizar memoria dinamica.

12. No modificar la cadena original.

13. Recorrer la bitacora una sola vez.

Ejemplos:

fugas_en_log("m f") = 0
fugas_en_log("m m f") = 1
fugas_en_log("f") = -1

Output:

Entrega solamente codigo modular en C
y su analisis de complejidad.

No incluyas la funcion main().
No modifiques las firmas oficiales.
No utilices bibliotecas externas.

El codigo debe compilar utilizando:

-std=c11 -Wall -Wextra -Werror

La funcion bloques_arena debe tener
complejidad temporal O(1).

La funcion fugas_en_log debe tener
complejidad temporal O(n).

Ambas funciones deben utilizar una
complejidad espacial auxiliar O(1).
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion39.h"
#include <ctype.h>
#include <limits.h>
#include <stddef.h>

/* Calcular los bloques de memoria necesarios. */
int bloques_arena(int objetos, int tamano, int bloque) {

    /* Validar los parametros recibidos. */
    if (objetos < 0 || tamano <= 0 || bloque <= 0)
        return -1;

    /* Calcular la cantidad total de bytes. */
    long long bytes = (long long)objetos * tamano;

    /* Redondear hacia arriba. */
    long long resultado = (bytes + bloque - 1) / bloque;

    /* Evitar desbordamiento del resultado. */
    if (resultado > INT_MAX)
        return -1;

    return (int)resultado;
}

/* Procesar una reserva o liberacion de memoria. */
static int procesar_evento(char evento, int *reservas) {

    switch (evento) {

        case 'm':

            /* Evitar desbordamiento del contador. */
            if (*reservas == INT_MAX)
                return -1;

            (*reservas)++;
            return 0;

        case 'f':

            /* Detectar liberaciones inconsistentes. */
            if (*reservas == 0)
                return -1;

            (*reservas)--;
            return 0;

        default:

            /* Evento no reconocido. */
            return -1;
    }
}

/* Contabilizar las reservas pendientes. */
int fugas_en_log(const char *log) {

    /* Validar el puntero recibido. */
    if (log == NULL)
        return -1;

    int reservas = 0;
    const char *p = log;

    /* Recorrer la bitacora de eventos. */
    while (*p != '\0') {

        /* Ignorar caracteres de separacion. */
        if (isspace((unsigned char)*p)) {

            p++;
            continue;
        }

        /* Obtener el evento actual. */
        char evento = *p++;

        /* Validar que el token tenga un caracter. */
        if (*p != '\0' &&
            !isspace((unsigned char)*p))
            return -1;

        /* Procesar la reserva o liberacion. */
        if (procesar_evento(evento, &reservas) == -1)
            return -1;
    }

    /* Retornar las reservas que siguen activas. */
    return reservas;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Compilación de programas largos

### Salida del harness
```text
=== AUDITORIA SESION 39 - Inspeccion de tiempos y fugas de memoria ===
Caso                               esperado:              obtenido:              resultado
[ 1] bloques_arena(1000, 32, 4096)      esperado: 8            obtenido: 8            OK
[ 2] bloques_arena(10, 32, 1024)        esperado: 1            obtenido: 1            OK
[ 3] bloques_arena(0, 32, 4096)         esperado: 0            obtenido: 0            OK
[ 4] fugas_en_log("m f")                esperado: 0            obtenido: 0            OK
[ 5] fugas_en_log("m m f")              esperado: 1            obtenido: 1            OK
[ 6] fugas_en_log("f")                  esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion39.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
