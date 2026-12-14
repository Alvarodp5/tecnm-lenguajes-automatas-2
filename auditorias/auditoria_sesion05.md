# Bitácora de Requerimientos y Auditoría IA — Sesión 05
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Recorridos del AST y Notación Polaca  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot  
**Matrícula:** 24531397 
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Impresión en Postorden / RPN  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue realizar el recorrido recursivo del árbol respetando el orden izquierdo, derecho y raíz. También fue necesario controlar la capacidad del buffer, separar correctamente los tokens mediante espacios y garantizar la terminación de la cadena sin provocar desbordamientos de memoria
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Invariantes de recorrido recursivo |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de recorrido
de árboles sintácticos abstractos (AST)
en lenguaje C.

Rol:
Actúa como ingeniero de software especializado
en sistemas y compiladores.

Especificación:
Implementa la función postorden(),
respetando la firma del archivo
api_sesion05.h.

Utiliza la estructura ASTNode y los tipos
NODO_NUM y NODO_BINOP.

Realiza el recorrido recursivo siguiendo
el orden izquierdo, derecho y raíz.

Convierte los nodos numéricos en cadenas
mediante snprintf().

Agrega los operadores después de recorrer
ambos hijos del nodo binario.

Separa los tokens mediante un solo espacio.

Escribe el resultado directamente
en el buffer proporcionado.

No utilices printf() para mostrar
el resultado directamente en consola.

Valida los punteros NULL y capacidades
menores o iguales a cero.

Un árbol NULL debe producir una cadena vacía.

Respeta la capacidad del buffer y garantiza
la terminación con '\0'.

Evita accesos fuera de los límites
y no utilices memoria dinámica.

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
#include "api_sesion05.h"
#include <stdio.h>

/* Agregar un token al buffer de salida. */
static void agregar_token(char *buf, int cap,
                          const char *token) {

    int usados = 0;

    /* Buscar el final de la cadena. */
    while (usados < cap - 1 && buf[usados] != '\0') {

        usados++;
    }

    /* Verificar el espacio disponible. */
    if (usados >= cap - 1) {
        return;
    }

    int i = 0;

    /* Separar los tokens mediante espacios. */
    if (usados > 0) {

        buf[usados++] = ' ';
    }

    /* Copiar el token respetando la capacidad. */
    while (token[i] != '\0' && usados < cap - 1) {

        buf[usados++] = token[i++];
    }

    /* Terminar correctamente la cadena. */
    buf[usados] = '\0';
}

/* Recorrer el arbol en postorden. */
static void recorrer(ASTNode *n, char *buf, int cap) {

    /* Validar el nodo y la capacidad. */
    if (n == NULL || cap <= 0) {
        return;
    }

    /* Procesar un nodo numerico. */
    if (n->tipo == NODO_NUM) {

        char token[32];

        snprintf(token, sizeof(token), "%d", n->valor);

        agregar_token(buf, cap, token);

        return;
    }

    /* Recorrer primero los hijos. */
    recorrer(n->izq, buf, cap);

    recorrer(n->der, buf, cap);

    /* Agregar el operador al final. */
    if (n->tipo == NODO_BINOP) {

        char token[2] = {n->op, '\0'};

        agregar_token(buf, cap, token);
    }
}

/* Generar la notacion polaca inversa. */
void postorden(ASTNode *n, char *buf, int cap) {

    /* Validar el buffer recibido. */
    if (buf == NULL || cap <= 0) {
        return;
    }

    /* Inicializar el buffer. */
    buf[0] = '\0';

    /* Iniciar el recorrido recursivo. */
    recorrer(n, buf, cap);
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Validación contra desbordamiento de pila

### Salida del harness
```text
=== AUDITORIA SESION 05 - Recorrido postorden y RPN ===
Caso                               esperado:              obtenido:              resultado
[ 1] hoja 42                            esperado: 42           obtenido: 42           OK
[ 2] 3+(5*2)                            esperado: 3 5 2 * +    obtenido: 3 5 2 * +    OK
[ 3] arbol NULL                         esperado:              obtenido:              OK
[ 4] (1+2)*(3+4)
     esperado: 1 2 + 3 4 + *
     obtenido: 1 2 + 3 4 + *
     -> OK
[ 5] 8-3                                esperado: 8 3 -        obtenido: 8 3 -        OK

RESULTADO: 5/5 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion05.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
