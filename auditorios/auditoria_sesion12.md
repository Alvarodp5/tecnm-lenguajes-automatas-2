# Bitácora de Requerimientos y Auditoría IA — Sesión 12
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Atributos de Símbolos y Memoria  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot
**Matrícula:** 24531397
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Estructura de registro de símbolos  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue determinar correctamente el espacio que ocupa cada tipo de dato y calcular su desplazamiento dentro de la memoria, respetando las reglas de alineación establecidas.

No todas las variables ocupan la misma cantidad de bytes. Por ejemplo, una variable de tipo char ocupa un byte, mientras que una variable de tipo double ocupa ocho bytes según el contrato de esta sesión.

Fue necesario comprender que el compilador no puede almacenar todas las variables consecutivamente sin considerar su alineación, debido a que algunos tipos requieren comenzar en posiciones específicas de memoria.

Para solucionar este problema se implementó una fórmula matemática que permite redondear el cursor hasta el siguiente desplazamiento válido, dependiendo del tamaño del tipo de dato.

También se incorporaron validaciones para detectar tipos desconocidos, registros NULL, cursores negativos y posibles desbordamientos aritméticos mediante la constante INT_MAX.

Esta práctica permitió comprender cómo un compilador administra los atributos de los símbolos y organiza las variables dentro de un marco de pila, evitando la asignación incorrecta de posiciones de memoria.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Cálculo de desplazamientos y alineación |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de administración
de memoria para un compilador en lenguaje C,
utilizando Google Colab y GCC.

El módulo debe calcular el tamaño de los tipos
de datos y asignar desplazamientos alineados
dentro de los registros de símbolos.

Rol:
Actúa como ingeniero de software especializado
en sistemas, compiladores, arquitectura de
computadoras y administración de memoria.

Especificación:
Implementa las siguientes funciones,
respetando el contrato api_sesion12.h:

int ancho_de_tipo(const char *tipo);

int asignar_offset(Simbolo *simbolo,
                   int cursor);

Utiliza la estructura Simbolo definida
en el archivo de cabecera.

La función ancho_de_tipo() debe reconocer
los siguientes tipos y tamaños:

char:    1 byte.
short:   2 bytes.
int:     4 bytes.
float:   4 bytes.
double:  8 bytes.
puntero: 8 bytes.

Si el tipo es desconocido o NULL,
devuelve -1.

La función asignar_offset() debe:

1. Validar que el registro no sea NULL.

2. Rechazar cursores negativos.

3. Obtener el ancho del tipo mediante
   la función ancho_de_tipo().

4. Rechazar tipos desconocidos.

5. Calcular el desplazamiento alineado
   utilizando la siguiente fórmula:

   alineado = ((cursor + ancho - 1)
               / ancho) * ancho;

6. Verificar posibles desbordamientos
   aritméticos mediante INT_MAX.

7. Almacenar el desplazamiento calculado
   en simbolo->offset.

8. Devolver el cursor correspondiente
   a la siguiente posición disponible:

   alineado + ancho

9. Garantizar que el cursor no retroceda
   y que el desplazamiento sea múltiplo
   del ancho del tipo.

10. No modificar el registro cuando
    se detecte un argumento inválido
    o un desbordamiento.

No utilices memoria dinámica ni bibliotecas
externas no estándar.

Salida:
Entrega únicamente código modular en C
y su análisis de complejidad temporal
y espacial.

No incluyas la función main().

Respeta las firmas del contrato original
y permite la compilación mediante GCC
con -Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion12.h"
#include <string.h>
#include <stddef.h>
#include <limits.h>

/* Determinar el ancho de un tipo de dato. */
int ancho_de_tipo(const char *tipo) {

    /* Validar el puntero recibido. */
    if (tipo == NULL) {
        return -1;
    }

    /* Identificar el tipo y su tamaño. */
    if (strcmp(tipo, "char") == 0)
        return 1;

    else if (strcmp(tipo, "short") == 0)
        return 2;

    else if (strcmp(tipo, "int") == 0)
        return 4;

    else if (strcmp(tipo, "float") == 0)
        return 4;

    else if (strcmp(tipo, "double") == 0)
        return 8;

    else if (strcmp(tipo, "puntero") == 0)
        return 8;

    /* Tipo desconocido. */
    return -1;
}

/* Calcular y asignar un offset alineado. */
int asignar_offset(Simbolo *simbolo,
                   int cursor) {

    /* Validar los argumentos. */
    if (simbolo == NULL || cursor < 0) {
        return -1;
    }

    /* Obtener el tamaño del tipo. */
    int ancho = ancho_de_tipo(simbolo->tipo);

    if (ancho == -1) {
        return -1;
    }

    /* Prevenir desbordamiento aritmetico. */
    if (cursor > INT_MAX - (ancho - 1)) {
        return -1;
    }

    /* Calcular el desplazamiento alineado. */
    int alineado =
        ((cursor + ancho - 1) / ancho) * ancho;

    /* Validar el siguiente cursor. */
    if (alineado > INT_MAX - ancho) {
        return -1;
    }

    /* Actualizar el registro del simbolo. */
    simbolo->offset = alineado;

    /* Devolver la siguiente posicion libre. */
    return alineado + ancho;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Alineación de tipos y tamaños en bytes

### Salida del harness
```text
=== AUDITORIA SESION 12 - Registro de simbolo y offsets alineados ===
Caso                               esperado:              obtenido:              resultado
[ 1] ancho_de_tipo("int")               esperado: 4            obtenido: 4            OK
[ 2] ancho_de_tipo("double")            esperado: 8            obtenido: 8            OK
[ 3] int en cursor 0                    esperado: 4            obtenido: 4            OK
[ 4] char e int: offset de b            esperado: 4            obtenido: 4            OK
[ 5] double desde cursor 4              esperado: 8            obtenido: 8            OK
[ 6] registro NULL                      esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion12.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
