# Bitácora de Requerimientos y Auditoría IA — Sesión 32
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Asignación Ingenua de Registros  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot
**Matrícula:** 24531397 
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Asignador directo de temporales a registros  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante la implementación manual fue comprender cómo asignar una posición de memoria a cada variable temporal generada durante la traducción del código de tres direcciones a ensamblador x86-64.

Fue necesario establecer una relación entre el identificador del temporal y su desplazamiento dentro del marco de pila, considerando que cada temporal ocupa ocho bytes de memoria.

Otro problema fue convertir correctamente los caracteres numéricos del temporal en un valor entero. Por ejemplo, para interpretar t7, fue necesario extraer el número siete y calcular su desplazamiento correspondiente.

También se implementaron validaciones para evitar nombres incorrectos, punteros nulos, índices negativos y posibles desbordamientos durante las operaciones aritméticas.

Respecto a la asignación de registros, se estableció un conjunto fijo de cuatro registros de trabajo: %rax, %rbx, %r10 y %r11.

Cuando se solicita un registro fuera del conjunto disponible, el programa devuelve "ninguno", evitando acceder a posiciones inexistentes.

Esta práctica permitió comprender que los registros de la CPU son recursos limitados y que el compilador necesita administrar tanto los registros físicos como las posiciones de memoria utilizadas por los temporales.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Uso de registros de propósito general |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando el backend de un compilador
denominado Lenguajito utilizando lenguaje C,
GCC y Google Colab.

Necesito implementar un sistema de asignacion
de temporales a posiciones de memoria y registros
de trabajo de la arquitectura x86-64.

Rol:
Actua como ingeniero de software especializado
en compiladores, lenguaje ensamblador,
arquitectura de computadoras y seguridad
de memoria.

Especificacion:
Respeta el contrato declarado en api_sesion32.h.

Implementa las siguientes funciones:

int slot_temporal(const char *temporal);

const char *registro_de_trabajo(int indice);

La funcion slot_temporal debe:

1. Recibir el nombre de un temporal.
2. Validar que comience con la letra t.
3. Comprobar que contenga uno o mas digitos.
4. Rechazar caracteres no numericos.
5. Validar punteros nulos.
6. Convertir el identificador a un entero.
7. Asignar ocho bytes a cada temporal.
8. Calcular el desplazamiento mediante:

   desplazamiento = -8 * (N + 1)

9. Evitar desbordamientos aritmeticos.
10. Retornar cero cuando el nombre sea invalido.

La funcion registro_de_trabajo debe:

1. Recibir un indice entero.
2. Utilizar el siguiente conjunto de registros:

   0 -> %rax
   1 -> %rbx
   2 -> %r10
   3 -> %r11

3. Retornar "ninguno" cuando el indice sea
   negativo o mayor o igual a cuatro.
4. Evitar accesos fuera de los limites.
5. No utilizar memoria dinamica.

Ejemplos:

slot_temporal("t0") -> -8
slot_temporal("t1") -> -16
slot_temporal("t7") -> -64
slot_temporal("x")  -> 0

registro_de_trabajo(0) -> %rax
registro_de_trabajo(3) -> %r11
registro_de_trabajo(4) -> ninguno

Output:
Entrega solamente codigo modular en lenguaje C
y su analisis de complejidad.

No incluyas la funcion main().
No modifiques las firmas del contrato.
Utiliza bibliotecas estandar.

El codigo debe compilar correctamente con:

-std=c11 -Wall -Wextra -Werror
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion32.h"
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <stddef.h>

/* Validar el nombre del temporal. */
static int nombre_valido(const char *temporal) {

    if (!temporal || temporal[0] != 't')
        return 0;

    const char *p = temporal + 1;

    if (*p == '\0')
        return 0;

    for (; *p != '\0'; p++) {

        if (*p < '0' || *p > '9')
            return 0;
    }

    return 1;
}

/* Calcular el desplazamiento en la pila. */
int slot_temporal(const char *temporal) {

    if (!nombre_valido(temporal))
        return 0;

    char *fin;

    errno = 0;

    long long numero = strtoll(
        temporal + 1, &fin, 10
    );

    if (errno == ERANGE || *fin != '\0')
        return 0;

    long long limite =
        -(long long)INT_MIN / 8 - 1;

    if (numero < 0 || numero > limite)
        return 0;

    return (int)(-8LL * (numero + 1));
}

/* Seleccionar un registro de trabajo. */
const char *registro_de_trabajo(int indice) {

    static const char *const registros[] = {

        "%rax",
        "%rbx",
        "%r10",
        "%r11"
    };

    if (indice < 0 || indice >= 4)
        return "ninguno";

    return registros[indice];
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Mapeo eficiente de registros RAX, RBX

### Salida del harness
```text
=== AUDITORIA SESION 32 - Asignador directo de temporales a registros ===
Caso                               esperado:              obtenido:              resultado
[ 1] slot_temporal("t0")                esperado: -8           obtenido: -8           OK
[ 2] slot_temporal("t7")                esperado: -64          obtenido: -64          OK
[ 3] slot_temporal("x")                 esperado: 0            obtenido: 0            OK
[ 4] registro_de_trabajo(0)             esperado: %rax         obtenido: %rax         OK
[ 5] registro_de_trabajo(3)             esperado: %r11         obtenido: %r11         OK
[ 6] registro_de_trabajo(4)             esperado: ninguno      obtenido: ninguno      OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion32.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
