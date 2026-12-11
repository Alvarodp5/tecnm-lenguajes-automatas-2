# Bitácora de Requerimientos y Auditoría IA — Sesión 21
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Fundamentos de Código de 3 Direcciones  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot 
**Matrícula:** 24531397
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Representación en Cuádruplos (op,a,b,r)  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue comprender cómo representar las operaciones aritméticas y las instrucciones de un programa mediante una estructura intermedia denominada cuádruplo.

Cada cuádruplo contiene cuatro elementos: el operador, el primer argumento, el segundo argumento y el resultado. Esta representación permite dividir expresiones complejas en instrucciones más sencillas que posteriormente pueden traducirse a lenguaje ensamblador.

Otro problema importante fue generar identificadores temporales únicos, como _t0, _t1 y _t2, evitando que diferentes operaciones utilicen accidentalmente el mismo nombre para almacenar sus resultados.

Para resolver este problema, se utilizó un contador recibido mediante un puntero, permitiendo actualizar su valor después de generar cada temporal.

También fue necesario controlar la capacidad del buffer de salida para evitar escrituras fuera de los límites de memoria. Para ello, se utilizó la función snprintf(), que permite establecer una cantidad máxima de caracteres.

Finalmente, se implementó el manejo de argumentos NULL, sustituyendo los operandos faltantes por un guion bajo. Esto permite representar correctamente instrucciones que no necesitan todos los campos de un cuádruplo, como las asignaciones simples y los saltos incondicionales.

Esta práctica permitió comprender los fundamentos de la generación de código intermedio y su importancia dentro de las etapas de un compilador.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Generación de temporales únicos (_t0..) |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de generación
de código intermedio para un compilador,
utilizando lenguaje C, Google Colab y GCC.

El módulo debe representar instrucciones
mediante cuádruplos y generar identificadores
temporales consecutivos.

Rol:
Actúa como ingeniero de software especializado
en compiladores, código de tres direcciones,
punteros y administración de memoria.

Especificación:
Respeta el contrato de api_sesion21.h.

Implementa las siguientes funciones:

void nuevo_temporal(
    char *dst,
    int cap,
    int *contador
);

void emitir_cuadruplo(
    char *dst,
    int cap,
    const char *op,
    const char *a1,
    const char *a2,
    const char *res
);

La función nuevo_temporal debe:

1. Validar el buffer de salida.
2. Validar el puntero contador.
3. Verificar que la capacidad sea positiva.
4. Generar nombres con el formato _tN.
5. Utilizar el valor actual del contador.
6. Incrementar el contador después de generar
   el temporal.
7. Utilizar snprintf() para limitar la escritura.
8. No utilizar variables globales.

Ejemplos:

contador = 0 -> _t0
contador = 7 -> _t7
contador = 10 -> _t10

La función emitir_cuadruplo debe:

1. Validar el buffer de salida.
2. Verificar que la capacidad sea positiva.
3. Representar las instrucciones con el formato:

   (op, a1, a2, res)

4. Sustituir cualquier argumento NULL por "_".
5. Respetar los espacios y separadores.
6. Evitar escrituras fuera del buffer.
7. Permitir operaciones aritméticas,
   asignaciones y saltos incondicionales.

Ejemplos:

(+, a, b, _t0)
(*, _t0, c, _t1)
(=, a, _, x)
(goto, L1, _, _)

Salida:
Entrega únicamente código modular en C
y su análisis de complejidad.

No incluyas la función main().

No utilices memoria dinámica, variables
globales ni bibliotecas externas.

Respeta las firmas originales del contrato.

El código debe compilar mediante GCC
con -Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion21.h"
#include <stdio.h>

/* Generar un identificador temporal unico. */
void nuevo_temporal(char *dst,
                    int cap,
                    int *contador) {

    /* Validar los argumentos recibidos. */
    if (dst == NULL || contador == NULL || cap <= 0) {
        return;
    }

    /* Generar el nombre del temporal. */
    snprintf(dst, (size_t)cap, "_t%d", *contador);

    /* Actualizar el contador. */
    *contador = *contador + 1;
}

/* Representar una instruccion mediante un cuadruplo. */
void emitir_cuadruplo(char *dst, int cap,
                      const char *op,
                      const char *a1,
                      const char *a2,
                      const char *res) {

    /* Validar el buffer de salida. */
    if (dst == NULL || cap <= 0) {
        return;
    }

    /* Sustituir los argumentos NULL. */
    const char *operador = op ? op : "_";
    const char *arg1 = a1 ? a1 : "_";
    const char *arg2 = a2 ? a2 : "_";
    const char *resultado = res ? res : "_";

    /* Escribir el cuadruplo en el buffer. */
    snprintf(dst, (size_t)cap, "(%s, %s, %s, %s)",
             operador, arg1, arg2, resultado);
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Expresiones aritméticas compuestas

### Salida del harness
```text
=== AUDITORIA SESION 21 - Cuadruplos y temporales unicos ===
Caso                               esperado:              obtenido:              resultado
[ 1] nuevo_temporal(_t0)                esperado: _t0          obtenido: _t0          OK
[ 2] nuevo_temporal(_t7)                esperado: _t7          obtenido: _t7          OK
[ 3] cuadruplo de a + b
     esperado: (+, a, b, _t0)
     obtenido: (+, a, b, _t0)
     -> OK
[ 4] cuadruplo de _t0 * c
     esperado: (*, _t0, c, _t1)
     obtenido: (*, _t0, c, _t1)
     -> OK
[ 5] asignacion simple                  esperado: (=, a, _, x) obtenido: (=, a, _, x) OK
[ 6] goto sin operandos
     esperado: (goto, L1, _, _)
     obtenido: (goto, L1, _, _)
     -> OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion21.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
