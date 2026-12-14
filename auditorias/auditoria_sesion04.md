# Bitácora de Requerimientos y Auditoría IA — Sesión 04
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Anatomía de un Árbol Sintáctico (AST)  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot
**Matrícula:** 24531397 
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Estructura de nodo binario (ASTNode)  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue reservar memoria dinámica para los nodos del árbol, distinguir entre nodos numéricos y operadores, y conectar correctamente los hijos izquierdo y derecho. También fue necesario controlar los punteros NULL y realizar la evaluación recursiva respetando la estructura del árbol.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Gramática E -> E + T | T con tipos de nodo |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un árbol sintáctico
abstracto (AST) para representar expresiones
aritméticas en lenguaje C.

Rol:
Actúa como ingeniero de software especializado
en sistemas y compiladores.

Especificación:
Implementa las funciones crear_numero(),
crear_binario() y evaluar(), respetando
las firmas del archivo api_sesion04.h.

Utiliza la estructura ASTNode y los tipos
NODO_NUM y NODO_BINOP.

Reserva memoria dinámica mediante malloc()
para cada nodo del árbol.

Los nodos numéricos deben almacenar
un valor entero y tener ambos hijos NULL.

Los nodos binarios deben almacenar
un operador y dos hijos.

Acepta únicamente los operadores +, - y *.

Valida los punteros NULL y los errores
de asignación de memoria.

Evalúa las expresiones mediante recursividad,
procesando primero los hijos izquierdo
y derecho y posteriormente el operador.

La función evaluar(NULL) debe devolver -1.

Respeta el orden de los operandos
y evita accesos incorrectos a memoria.

Salida:
Entrega únicamente código modular en C
y su análisis de complejidad.
No incluyas la función main().
El código debe compilar con
-Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion04.h"
#include <stdlib.h>

/* Crear un nodo numerico. */
ASTNode *crear_numero(int v) {

    ASTNode *n = malloc(sizeof(ASTNode));

    /* Validar la reserva de memoria. */
    if (n == NULL) {
        return NULL;
    }

    n->tipo = NODO_NUM;
    n->valor = v;
    n->op = '\0';
    n->izq = NULL;
    n->der = NULL;

    return n;
}

/* Crear un nodo de operacion binaria. */
ASTNode *crear_binario(char op,
                      ASTNode *izq,
                      ASTNode *der) {

    /* Validar los hijos del nodo. */
    if (izq == NULL || der == NULL) {
        return NULL;
    }

    /* Validar el operador recibido. */
    if (op != '+' && op != '-' && op != '*') {
        return NULL;
    }

    ASTNode *n = malloc(sizeof(ASTNode));

    if (n == NULL) {
        return NULL;
    }

    /* Inicializar el nodo binario. */
    n->tipo = NODO_BINOP;
    n->valor = 0;
    n->op = op;
    n->izq = izq;
    n->der = der;

    return n;
}

/* Evaluar recursivamente el arbol. */
int evaluar(ASTNode *n) {

    /* Validar un arbol vacio. */
    if (n == NULL) {
        return -1;
    }

    /* Devolver el valor de un nodo numerico. */
    if (n->tipo == NODO_NUM) {
        return n->valor;
    }

    /* Validar la estructura del nodo binario. */
    if (n->tipo != NODO_BINOP ||
        n->izq == NULL || n->der == NULL) {

        return -1;
    }

    /* Evaluar ambos hijos. */
    int izq = evaluar(n->izq);
    int der = evaluar(n->der);

    /* Aplicar la operacion correspondiente. */
    switch (n->op) {

        case '+':
            return izq + der;

        case '-':
            return izq - der;

        case '*':
            return izq * der;

        default:
            return -1;
    }
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Árbol vacío y evaluación de nodo raíz

### Salida del harness
```text
=== AUDITORIA SESION 04 - Nodo binario de AST ===
Caso                               esperado:              obtenido:              resultado
[ 1] evaluar(nodo 42)                   esperado: 42           obtenido: 42           OK
[ 2] evaluar(3+5*2)                     esperado: 13           obtenido: 13           OK
[ 3] hijo izquierdo de (* 5 2)          esperado: 5            obtenido: 5            OK
[ 4] operador guardado                  esperado: *            obtenido: *            OK
[ 5] evaluar(NULL)                      esperado: -1           obtenido: -1           OK
[ 6] evaluar(10-4)                      esperado: 6            obtenido: 6            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion04.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
