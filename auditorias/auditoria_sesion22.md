# Bitácora de Requerimientos y Auditoría IA — Sesión 22
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Generación de TAC para Expresiones  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot  
**Matrícula:** 24531397
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Traductor de nodos AST a TAC  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue implementar un algoritmo capaz de recorrer un árbol sintáctico abstracto (AST) y transformar sus operaciones en instrucciones de código de tres direcciones, respetando la precedencia de los operadores aritméticos.

Para resolver este problema, se implementó un recorrido recursivo en postorden, el cual permite procesar primero los hijos izquierdo y derecho de cada nodo antes de generar la instrucción correspondiente al operador.

Otra dificultad fue diferenciar los nodos que representan hojas de aquellos que contienen operaciones binarias. Las hojas representan valores o identificadores que pueden utilizarse directamente, mientras que los operadores necesitan generar una instrucción TAC y almacenar su resultado en un temporal.

También fue necesario administrar correctamente los identificadores temporales mediante un contador y una estructura de almacenamiento denominada Pool, evitando que las operaciones reutilizaran accidentalmente el mismo identificador.

Respecto a la seguridad de memoria, se implementaron validaciones para evitar procesar árboles nulos, nodos incompletos y cantidades de instrucciones superiores a la capacidad del arreglo.

Esta práctica permitió comprender cómo un compilador transforma una representación jerárquica de expresiones en una secuencia ordenada de instrucciones intermedias.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Conservación de precedencia de operadores |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un generador de código
intermedio para un compilador utilizando
lenguaje C, Google Colab y GCC.

Necesito transformar un árbol sintáctico
abstracto en instrucciones de código de
tres direcciones (TAC).

Rol:
Actúa como ingeniero de software especializado
en compiladores, estructuras de datos,
recursividad y generación de código intermedio.

Especificación:
Respeta el contrato definido en api_sesion22.h.

typedef struct Nodo {
    char tipo;
    char op;
    char valor[16];
    struct Nodo *izq;
    struct Nodo *der;
} Nodo;

Implementa la función:

int generar_tac(
    const Nodo *raiz,
    char lineas[][64],
    int max
);

Requerimientos:

1. Recorrer el árbol mediante postorden.
2. Procesar primero el hijo izquierdo.
3. Procesar después el hijo derecho.
4. Generar la instrucción del operador
   después de procesar ambos hijos.
5. Identificar las hojas mediante el tipo 'H'.
6. Identificar operadores binarios mediante 'B'.
7. No generar instrucciones para las hojas.
8. Generar un temporal único por operador.
9. Numerar los temporales desde _t0.
10. Utilizar una función auxiliar para generar
    los nombres temporales.
11. Respetar la precedencia representada
    por la estructura del árbol.
12. No superar el máximo de líneas permitido.
13. No escribir más de 63 caracteres por línea.
14. Validar punteros NULL.
15. Detectar nodos binarios incompletos.
16. Devolver la cantidad de líneas generadas.

Ejemplo:

Entrada:
a + b * c

Salida:
_t0 = b * c
_t1 = a + _t0

Entrada:
(a + b) * c

Salida:
_t0 = a + b
_t1 = _t0 * c

Salida:
Entrega únicamente código modular en C
y su análisis de complejidad.

No incluyas la función main().

Utiliza bibliotecas estándar y evita
reservaciones innecesarias de memoria dinámica.

Respeta la firma original del contrato.

El código debe ser compatible con GCC
y las opciones -Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion22.h"
#include <stdio.h>
#include <string.h>

/* Almacenamiento de identificadores temporales. */
typedef struct {
    char nombre[64][16];
    int usados;
} PoolIA;

/* Generar un nuevo temporal. */
static const char *crear_temporal(
    PoolIA *pool,
    int *contador
) {

    if (pool == NULL || contador == NULL ||
        pool->usados >= 64) {

        return "_t?";
    }

    snprintf(pool->nombre[pool->usados],
             sizeof pool->nombre[0],
             "_t%d", *contador);

    (*contador)++;

    return pool->nombre[pool->usados++];
}

/* Recorrer el AST y generar instrucciones TAC. */
static int generar_recursivo(
    const Nodo *nodo,
    char lineas[][64],
    int max,
    int *total,
    PoolIA *pool,
    int *contador,
    char salida[64]
) {

    char izq[64];
    char der[64];

    const char *temp;

    /* Validar el nodo recibido. */
    if (nodo == NULL) {
        return 0;
    }

    /* Procesar una hoja del arbol. */
    if (nodo->tipo == 'H') {

        snprintf(salida, 64, "%s", nodo->valor);

        return 1;
    }

    /* Validar los operadores binarios. */
    if (nodo->tipo != 'B' ||
        nodo->izq == NULL ||
        nodo->der == NULL) {

        return 0;
    }

    /* Procesar el hijo izquierdo. */
    if (!generar_recursivo(
            nodo->izq, lineas, max, total,
            pool, contador, izq)) {

        return 0;
    }

    /* Procesar el hijo derecho. */
    if (!generar_recursivo(
            nodo->der, lineas, max, total,
            pool, contador, der)) {

        return 0;
    }

    /* Verificar la capacidad disponible. */
    if (*total >= max || pool->usados >= 64) {
        return 0;
    }

    /* Crear un temporal para el resultado. */
    temp = crear_temporal(pool, contador);

    /* Generar la instruccion TAC. */
    snprintf(lineas[*total], 64,
             "%.15s = %.15s %c %.15s",
             temp, izq, nodo->op, der);

    /* Devolver el nombre del resultado. */
    snprintf(salida, 64, "%s", temp);

    (*total)++;

    return 1;
}

/* Funcion principal del traductor TAC. */
int generar_tac(
    const Nodo *raiz,
    char lineas[][64],
    int max
) {

    PoolIA pool = {{{0}}, 0};

    int contador = 0;
    int total = 0;

    char resultado[64];

    /* Validar los argumentos principales. */
    if (raiz == NULL ||
        lineas == NULL ||
        max <= 0) {

        return 0;
    }

    /* Iniciar el recorrido del arbol. */
    generar_recursivo(
        raiz, lineas, max, &total,
        &pool, &contador, resultado
    );

    /* Devolver la cantidad de instrucciones. */
    return total;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Expresiones anidadas con paréntesis

### Salida del harness
```text
=== AUDITORIA SESION 22 - Traductor de AST a TAC con precedencia ===
Caso                               esperado:              obtenido:              resultado
[ 1] a + b * c                          esperado: _t0 = b * c  obtenido: _t0 = b * c  OK
[ 2] a + b * c (2a linea)
     esperado: _t1 = a + _t0
     obtenido: _t1 = a + _t0
     -> OK
[ 3] (a + b) * c
     esperado: _t1 = _t0 * c
     obtenido: _t1 = _t0 * c
     -> OK
[ 4] x * (y - z) + w
     esperado: _t2 = _t1 + w
     obtenido: _t2 = _t1 + w
     -> OK
[ 5] hoja sin operaciones               esperado: 0            obtenido: 0            OK
[ 6] (a + b) * (c - d)
     esperado: _t2 = _t0 * _t1
     obtenido: _t2 = _t0 * _t1
     -> OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion22.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
