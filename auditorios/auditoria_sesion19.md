# Bitácora de Requerimientos y Auditoría IA — Sesión 19
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Estructuras (struct) y Miembros  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot 
**Matrícula:** 24531397 
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Offsets de miembros en estructuras  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue determinar la posición exacta que ocupa cada miembro de una estructura dentro de la memoria, considerando que los diferentes tipos de datos requieren distintos tamaños y condiciones de alineación.

Inicialmente, el problema consistió en comprender que el tamaño total de una estructura no siempre corresponde directamente a la suma de los tamaños de sus miembros, debido a que pueden existir espacios adicionales conocidos como padding o relleno de memoria.

Para resolver este problema, se implementó una función auxiliar que identifica el tamaño de cada tipo de dato. Posteriormente, se utilizó el operador módulo para calcular los bytes adicionales necesarios antes de almacenar cada miembro.

También fue necesario controlar la alineación máxima de la estructura, debido a que su tamaño final debe ajustarse al múltiplo correspondiente al miembro de mayor alineación.

Se incorporaron validaciones para detectar tipos desconocidos, miembros inexistentes, punteros NULL y cantidades negativas de campos.

Esta práctica permitió comprender cómo un compilador organiza los miembros de una estructura, calcula sus desplazamientos y determina la cantidad de memoria necesaria para representar tipos de datos compuestos.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Alineación de memoria por palabras |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de administración
de memoria para un compilador en lenguaje C,
utilizando Google Colab y GCC.

El módulo debe calcular los desplazamientos
de los miembros de una estructura y determinar
su tamaño total aplicando alineación y padding.

Rol:
Actúa como ingeniero de software especializado
en sistemas, compiladores, estructuras de datos
y organización de memoria.

Especificación:
Respeta el contrato definido en api_sesion19.h.

typedef struct Campo {
    const char *nombre;
    const char *tipo;
} Campo;

Implementa las siguientes funciones:

int offset_campo(
    const Campo *campos,
    int total,
    const char *nombre
);

int tamano_struct(
    const Campo *campos,
    int total
);

Utiliza los siguientes tamaños de datos:

char   = 1 byte
short  = 2 bytes
int    = 4 bytes
float  = 4 bytes
double = 8 bytes

La función offset_campo debe:

1. Validar los punteros recibidos.
2. Rechazar cantidades negativas de campos.
3. Recorrer los miembros en orden.
4. Identificar el tamaño de cada tipo.
5. Aplicar la alineación correspondiente.
6. Calcular el desplazamiento de cada miembro.
7. Comparar los nombres mediante strcmp().
8. Devolver el offset del miembro solicitado.
9. Devolver -1 si el miembro no existe.
10. Rechazar tipos desconocidos encontrados
    durante el recorrido.

La función tamano_struct debe:

1. Recorrer todos los miembros.
2. Aplicar la alineación de cada tipo.
3. Acumular el tamaño de los miembros.
4. Identificar la alineación máxima.
5. Aplicar el padding final.
6. Devolver el tamaño total en bytes.
7. Devolver cero si no existen campos.
8. Devolver -1 ante dimensiones negativas
   o tipos desconocidos.

Salida:
Entrega únicamente código modular en C
y su análisis de complejidad.

No incluyas la función main().

No utilices memoria dinámica ni bibliotecas
externas no estándar.

Respeta las firmas originales del contrato
y permite la compilación mediante GCC
con -Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion19.h"
#include <string.h>

/* Obtener el ancho de cada tipo de dato. */
static int obtener_ancho(const char *tipo) {

    if (tipo == NULL)
        return -1;

    if (strcmp(tipo, "char") == 0)
        return 1;

    if (strcmp(tipo, "short") == 0)
        return 2;

    if (strcmp(tipo, "int") == 0)
        return 4;

    if (strcmp(tipo, "float") == 0)
        return 4;

    if (strcmp(tipo, "double") == 0)
        return 8;

    return -1;
}

/* Calcular el desplazamiento de un miembro. */
int offset_campo(const Campo *campos,
                 int total,
                 const char *nombre) {

    int offset = 0;

    /* Validar los argumentos recibidos. */
    if (campos == NULL || nombre == NULL || total < 0)
        return -1;

    /* Recorrer los miembros de la estructura. */
    for (int i = 0; i < total; i++) {

        int ancho = obtener_ancho(campos[i].tipo);

        /* Validar el tipo y el nombre del miembro. */
        if (ancho < 0 || campos[i].nombre == NULL)
            return -1;

        /* Aplicar la alineacion correspondiente. */
        offset += (ancho - offset % ancho) % ancho;

        /* Buscar el miembro solicitado. */
        if (strcmp(campos[i].nombre, nombre) == 0)
            return offset;

        /* Avanzar al siguiente miembro. */
        offset += ancho;
    }

    /* El miembro solicitado no existe. */
    return -1;
}

/* Calcular el tamano total de la estructura. */
int tamano_struct(const Campo *campos, int total) {

    int offset = 0;
    int alineacion_maxima = 1;

    /* Validar la cantidad de campos. */
    if (total < 0 || (total > 0 && campos == NULL))
        return -1;

    /* Recorrer todos los miembros. */
    for (int i = 0; i < total; i++) {

        int ancho = obtener_ancho(campos[i].tipo);

        /* Rechazar tipos desconocidos. */
        if (ancho < 0)
            return -1;

        /* Aplicar padding antes del miembro. */
        offset += (ancho - offset % ancho) % ancho;

        /* Acumular el tamano del miembro. */
        offset += ancho;

        /* Actualizar la alineacion maxima. */
        if (ancho > alineacion_maxima)
            alineacion_maxima = ancho;
    }

    /* Aplicar el padding final. */
    offset += (alineacion_maxima -
               offset % alineacion_maxima)
               % alineacion_maxima;

    return offset;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Acceso a miembros inexistentes

### Salida del harness
```text
=== AUDITORIA SESION 19 - Offsets de miembros y tamano de struct ===
Caso                               esperado:              obtenido:              resultado
[ 1] struct char e int: b               esperado: 4            obtenido: 4            OK
[ 2] struct de tres campos: c           esperado: 8            obtenido: 8            OK
[ 3] tamano total con padding           esperado: 12           obtenido: 12           OK
[ 4] double seguido de char             esperado: 16           obtenido: 16           OK
[ 5] miembro inexistente                esperado: -1           obtenido: -1           OK
[ 6] struct sin campos                  esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion19.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
