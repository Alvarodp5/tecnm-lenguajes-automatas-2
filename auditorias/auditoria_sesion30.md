# Bitácora de Requerimientos y Auditoría IA — Sesión 30
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Hito 3: Generador de TAC End-to-End  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot
**Matrícula:** 24531397
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Traductor completo de AST a TAC  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue integrar la generación de código de tres direcciones con las técnicas de optimización estudiadas durante las sesiones anteriores.

Fue necesario recorrer recursivamente el árbol sintáctico abstracto (AST), identificar los nodos numéricos, las variables y las operaciones binarias, respetando la precedencia de los operadores.

Otro problema importante fue determinar cuándo una operación debía generar una instrucción TAC y cuándo podía resolverse directamente durante la compilación mediante el plegado de constantes.

También fue necesario controlar la generación de temporales para evitar instrucciones innecesarias y garantizar que cada temporal tuviera un identificador diferente.

Respecto a la memoria, se utilizaron arreglos de tamaño fijo para almacenar los resultados parciales y las instrucciones generadas. Esto requirió comprobar la capacidad disponible antes de escribir información.

Además, se incorporaron validaciones para evitar divisiones entre cero, desbordamientos aritméticos y accesos mediante punteros nulos.

La integración de estas características permitió construir un traductor capaz de generar código intermedio optimizado y conservar el resultado de la expresión original.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Contrato de Emisión Lineal Optimizada |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando el Hito 3 de un compilador
denominado Lenguajito, utilizando lenguaje C,
GCC y Google Colab.

Necesito integrar la generacion de codigo de
tres direcciones con las tecnicas de optimizacion
estudiadas durante las sesiones anteriores.

Rol:
Actua como ingeniero de software especializado
en compiladores, estructuras de datos,
optimizacion de codigo intermedio y seguridad
de memoria.

Especificacion:
Respeta el contrato declarado en api_sesion30.h.

Implementa la siguiente funcion:

int generar_tac_opt(
    const Nodo *raiz,
    char lineas[][64],
    int max,
    char *resultado,
    int cap
);

La implementacion debe:

1. Recorrer recursivamente el AST.
2. Identificar nodos numericos de tipo N.
3. Identificar variables de tipo V.
4. Identificar operaciones binarias de tipo B.
5. Respetar la precedencia representada por el AST.
6. Aplicar plegado de constantes.
7. Resolver operaciones de suma, resta,
   multiplicacion y division.
8. Aplicar las identidades algebraicas:
   x + 0 = x
   x * 1 = x
   x * 0 = 0
9. Evitar el plegado de divisiones entre cero.
10. Detectar desbordamientos aritmeticos.
11. Generar temporales unicos como _t0, _t1 y _t2.
12. Emitir solamente las operaciones necesarias.
13. Validar la capacidad del arreglo de salida.
14. Validar los punteros recibidos.
15. Evitar escrituras fuera de los limites.
16. Guardar el literal o temporal final
    en el parametro resultado.
17. Retornar el numero de instrucciones emitidas.
18. Utilizar funciones auxiliares modulares.

Ejemplo:

Entrada:
x + 2 * 3

Salida TAC:
_t0 = x + 6

Resultado:
_t0

Numero de instrucciones:
1

Segundo ejemplo:

Entrada:
(2 + 3) * (4 + 5)

Salida TAC:
Sin instrucciones.

Resultado:
45

Numero de instrucciones:
0

Output:
Entrega solamente codigo modular en C
y su analisis de complejidad.

No incluyas la funcion main().
No modifiques las firmas del contrato.
No utilices memoria dinamica innecesaria.
Utiliza bibliotecas estandar y las funciones
de comprobacion de desbordamiento de GCC.

El codigo debe ser compatible con:
-Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion30.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

/* Contexto de generacion de instrucciones TAC. */
typedef struct {
    char (*lineas)[64];
    int max;
    int total;
} Contexto;

/* Identificar y convertir constantes enteras. */
static int entero(const char *s, long *valor) {

    if (!s || !*s)
        return 0;

    const char *p = s;

    if (*p == '+' || *p == '-')
        p++;

    if (!*p)
        return 0;

    for (; *p; p++) {

        if (*p < '0' || *p > '9')
            return 0;
    }

    char *fin;

    errno = 0;

    long v = strtol(s, &fin, 10);

    if (errno == ERANGE || *fin != '\0')
        return 0;

    *valor = v;

    return 1;
}

/* Resolver operaciones constantes de forma segura. */
static int calcular(char op, long a,
                    long b, long *r) {

    switch (op) {

        case '+':
            return !__builtin_add_overflow(a, b, r);

        case '-':
            return !__builtin_sub_overflow(a, b, r);

        case '*':
            return !__builtin_mul_overflow(a, b, r);

        case '/':

            if (b == 0 ||
                (a == LONG_MIN && b == -1))
                return 0;

            *r = a / b;

            return 1;

        default:
            return 0;
    }
}

/* Traducir recursivamente el AST a TAC optimizado. */
static int traducir(const Nodo *n,
                    Contexto *ctx,
                    char salida[32]) {

    if (!n)
        return 0;

    if (n->tipo == 'N' || n->tipo == 'V') {

        snprintf(salida, 32, "%.15s", n->valor);

        return 1;
    }

    if (n->tipo != 'B')
        return 0;

    char izquierda[32] = "";
    char derecha[32] = "";

    if (!traducir(n->izq, ctx, izquierda) ||
        !traducir(n->der, ctx, derecha))
        return 0;

    long a = 0;
    long b = 0;
    long r = 0;

    int constanteA = entero(izquierda, &a);
    int constanteB = entero(derecha, &b);

    /* Plegado de constantes. */
    if (constanteA && constanteB &&
        calcular(n->op, a, b, &r)) {

        snprintf(salida, 32, "%ld", r);

        return 1;
    }

    /* Identidades algebraicas. */
    if (constanteB) {

        if ((n->op == '+' && b == 0) ||
            (n->op == '*' && b == 1)) {

            strcpy(salida, izquierda);

            return 1;
        }

        if (n->op == '*' && b == 0) {

            strcpy(salida, "0");

            return 1;
        }
    }

    /* Generacion de TAC. */
    if (ctx->total >= ctx->max)
        return 0;

    snprintf(salida, 32, "_t%d", ctx->total);

    int escritos = snprintf(
        ctx->lineas[ctx->total], 64,
        "%s = %s %c %s",
        salida, izquierda, n->op, derecha
    );

    if (escritos < 0 || escritos >= 64)
        return 0;

    ctx->total++;

    return 1;
}

/* Funcion principal del contrato. */
int generar_tac_opt(const Nodo *raiz,
                    char lineas[][64],
                    int max,
                    char *resultado,
                    int cap) {

    if (!resultado || cap <= 0)
        return 0;

    resultado[0] = '\0';

    if (!raiz || !lineas || max < 0)
        return 0;

    Contexto ctx = {
        .lineas = lineas,
        .max = max,
        .total = 0
    };

    char salida[32] = "";

    if (!traducir(raiz, &ctx, salida))
        return 0;

    int escritos = snprintf(
        resultado, cap, "%s", salida
    );

    if (escritos < 0 || escritos >= cap) {

        resultado[0] = '\0';

        return 0;
    }

    return ctx.total;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Suite de 5 programas complejos

### Salida del harness
```text
=== AUDITORIA SESION 30 - AST a TAC optimizado de punta a punta ===
Caso                               esperado:              obtenido:              resultado
[ 1] x + 2 * 3 (linea)                  esperado: _t0 = x + 6  obtenido: _t0 = x + 6  OK
[ 2] x + 2 * 3 (resultado)              esperado: _t0          obtenido: _t0          OK
[ 3] x * y + 2 * 3
     esperado: _t1 = _t0 + 6
     obtenido: _t1 = _t0 + 6
     -> OK
[ 4] todo constante: sin lineas         esperado: 0            obtenido: 0            OK
[ 5] todo constante: resultado          esperado: 45           obtenido: 45           OK
[ 6] x + 0 (identidad)                  esperado: x            obtenido: x            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion30.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
