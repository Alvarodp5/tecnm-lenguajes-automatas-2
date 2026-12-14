# Bitácora de Requerimientos y Auditoría IA — Sesión 28
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Optimización: Constant Folding  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot 
**Matrícula:** 24531397
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Plegado y simplificación de constantes  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue identificar cuándo una expresión aritmética puede resolverse durante la compilación, sin necesidad de realizar la operación durante la ejecución del programa.

Fue necesario diferenciar los operandos numéricos de las variables, debido a que únicamente las expresiones cuyos operandos son constantes conocidas pueden evaluarse directamente mediante el plegado de constantes.

También fue necesario implementar identidades algebraicas que permiten simplificar operaciones como x + 0, x * 1 y x * 0, conservando el significado original de las instrucciones.

Otro problema importante fue controlar las divisiones entre cero y los desbordamientos aritméticos, debido a que estas operaciones podrían ocasionar errores durante el proceso de optimización.

Para prevenir problemas de memoria, se utilizaron funciones de validación de cadenas, comprobaciones de punteros NULL y límites de capacidad mediante snprintf().

Esta práctica permitió comprender cómo un compilador puede reducir la cantidad de operaciones aritméticas que se ejecutan, sin modificar el resultado esperado del programa
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Reducción estática en compilación |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un modulo de optimizacion
de codigo intermedio para un compilador,
utilizando lenguaje C, GCC y Google Colab.

Necesito implementar el plegado de constantes
(Constant Folding) y la simplificacion de
identidades algebraicas en instrucciones TAC.

Rol:
Actua como ingeniero de software especializado
en compiladores, optimizacion de codigo,
operaciones aritmeticas y seguridad de memoria.

Especificacion:
Respeta el contrato de api_sesion28.h.

Implementa la siguiente funcion:

void plegar(
    char *dst,
    int cap,
    const char *res,
    const char *op,
    const char *a,
    const char *b
);

La funcion debe:

1. Validar los punteros recibidos.
2. Verificar la capacidad del buffer de salida.
3. Identificar operandos enteros completos.
4. Aceptar numeros positivos y negativos.
5. Rechazar cadenas numericas invalidas.
6. Resolver sumas, restas, multiplicaciones
   y divisiones entre constantes.
7. Detectar desbordamientos aritmeticos.
8. Evitar divisiones entre cero.
9. Simplificar x + 0 como x.
10. Simplificar x * 1 como x.
11. Simplificar x * 0 como 0.
12. Conservar las operaciones que no puedan
    resolverse durante la compilacion.
13. Utilizar snprintf para controlar la salida.
14. Detectar instrucciones truncadas.
15. Conservar el significado original del TAC.

Ejemplos:

_t0 = 3 + 5   -> _t0 = 8
_t0 = 2 * 3   -> _t0 = 6
_t0 = 7 - 10  -> _t0 = -3
_t0 = x + 0   -> _t0 = x
_t0 = x * 1   -> _t0 = x
_t0 = x * 0   -> _t0 = 0
_t0 = x + y   -> _t0 = x + y
_t0 = 10 / 0  -> _t0 = 10 / 0

Salida:
Entrega unicamente codigo modular en C
y su analisis de complejidad.

No incluyas la funcion main().
No utilices memoria dinamica.
No utilices bibliotecas externas.
Respeta las firmas originales del contrato.

El codigo debe compilar mediante GCC
con -Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion28.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

/* Identificar si una cadena es un entero valido. */
static int es_entero(const char *texto, long *valor) {

    if (!texto || !valor || *texto == '\0')
        return 0;

    const char *p = texto;

    if (*p == '+' || *p == '-')
        p++;

    if (*p == '\0')
        return 0;

    while (*p) {

        if (*p < '0' || *p > '9')
            return 0;

        p++;
    }

    char *fin;

    errno = 0;

    long numero = strtol(texto, &fin, 10);

    if (errno == ERANGE || *fin != '\0')
        return 0;

    *valor = numero;

    return 1;
}

/* Resolver operaciones aritmeticas de forma segura. */
static int calcular(const char *op, long a,
                    long b, long *resultado) {

    if (strcmp(op, "+") == 0)
        return !__builtin_add_overflow(
            a, b, resultado);

    if (strcmp(op, "-") == 0)
        return !__builtin_sub_overflow(
            a, b, resultado);

    if (strcmp(op, "*") == 0)
        return !__builtin_mul_overflow(
            a, b, resultado);

    if (strcmp(op, "/") == 0) {

        if (b == 0 ||
            (a == LONG_MIN && b == -1))
            return 0;

        *resultado = a / b;

        return 1;
    }

    return 0;
}

/* Aplicar plegado de constantes e identidades. */
void plegar(char *dst, int cap,
            const char *res, const char *op,
            const char *a, const char *b) {

    if (!dst || cap <= 0)
        return;

    if (!res || !op || !a || !b) {

        dst[0] = '\0';

        return;
    }

    long va = 0;
    long vb = 0;
    long resultado = 0;

    int constanteA = es_entero(a, &va);
    int constanteB = es_entero(b, &vb);

    int r;

    /* Plegado de dos operandos constantes. */
    if (constanteA && constanteB &&
        calcular(op, va, vb, &resultado)) {

        r = snprintf(dst, cap,
                     "%s = %ld",
                     res, resultado);

    /* Identidades x + 0 y x * 1. */
    } else if (constanteB &&
               ((strcmp(op, "+") == 0 && vb == 0) ||
                (strcmp(op, "*") == 0 && vb == 1))) {

        r = snprintf(dst, cap,
                     "%s = %s", res, a);

    /* Identidad x * 0. */
    } else if (constanteB &&
               strcmp(op, "*") == 0 && vb == 0) {

        r = snprintf(dst, cap,
                     "%s = 0", res);

    /* Conservar la instruccion original. */
    } else {

        r = snprintf(dst, cap,
                     "%s = %s %s %s",
                     res, a, op, b);
    }

    /* Detectar errores de escritura o truncamiento. */
    if (r < 0 || r >= cap)
        dst[0] = '\0';
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Simplificación de expresiones constantes

### Salida del harness
```text
=== AUDITORIA SESION 28 - Plegado de constantes e identidades ===
Caso                               esperado:              obtenido:              resultado
[ 1] 3 + 5                              esperado: _t0 = 8      obtenido: _t0 = 8      OK
[ 2] 2 * 3                              esperado: _t0 = 6      obtenido: _t0 = 6      OK
[ 3] 7 - 10                             esperado: _t0 = -3     obtenido: _t0 = -3     OK
[ 4] x + 0                              esperado: _t0 = x      obtenido: _t0 = x      OK
[ 5] x + y (sin plegar)                 esperado: _t0 = x + y  obtenido: _t0 = x + y  OK
[ 6] 10 / 0 (no plegar)                 esperado: _t0 = 10 / 0 obtenido: _t0 = 10 / 0 OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion28.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
