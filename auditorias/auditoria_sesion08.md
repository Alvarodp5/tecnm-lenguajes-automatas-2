# Bitácora de Requerimientos y Auditoría IA — Sesión 08
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Inferencia y Promoción de Tipos  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot
**Matrícula:** 24531397
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Reglas de casteo implícito  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue establecer las reglas que permiten determinar el tipo de dato resultante cuando se realiza una operación entre dos operandos de diferentes tipos. Para resolver este problema fue necesario comprender la jerarquía de los tipos primitivos y distinguir entre una promoción de tipo y una conversión que puede provocar pérdida de información.

Por ejemplo, cuando se realiza una operación entre un entero y un flotante, el resultado debe ser de tipo flotante según las reglas establecidas en esta práctica. Sin embargo, cuando se intenta convertir un tipo de mayor rango a uno de menor rango, existe la posibilidad de perder información.

También fue necesario considerar el tratamiento de TIPO_ERROR, evitando que una expresión incorrecta sea interpretada como una operación válida durante el análisis semántico del compilador.

La solución utiliza comparaciones entre los valores de una enumeración, lo cual permite implementar las reglas de promoción de manera sencilla, sin necesidad de utilizar memoria dinámica ni estructuras adicionales.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Promoción entera y ensanchamiento |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de inferencia
y promoción de tipos para un compilador
en lenguaje C, utilizando Google Colab y GCC.

Rol:
Actúa como ingeniero de software especializado
en sistemas, compiladores y análisis semántico.

Especificación:
Implementa las funciones promover(),
hay_perdida() y nombre_tipo(), respetando
las firmas del archivo api_sesion08.h.

Utiliza la enumeración Tipo, que contiene:

TIPO_ERROR = 0
TIPO_CHAR = 1
TIPO_INT = 2
TIPO_FLOAT = 3

Respeta la siguiente jerarquía:

CHAR < INT < FLOAT

La función promover() debe recibir dos tipos
de datos y devolver el tipo de mayor rango.

Si ambos operandos tienen el mismo tipo,
debe devolver ese mismo tipo.

Si alguno de los operandos corresponde
a TIPO_ERROR, debe devolver TIPO_ERROR.

La función hay_perdida() debe recibir
el tipo de destino y el tipo de origen.

Debe devolver 1 cuando el destino sea
de menor rango que el origen.

Debe devolver 0 cuando ambos tipos sean
iguales o el destino tenga mayor rango.

Si alguno de los tipos corresponde a
TIPO_ERROR, devuelve 0 en hay_perdida(),
dejando el diagnóstico semántico a otra etapa.

La función nombre_tipo() debe devolver
el nombre correspondiente a cada tipo:

TIPO_ERROR: "error"
TIPO_CHAR: "char"
TIPO_INT: "int"
TIPO_FLOAT: "float"

Para valores desconocidos debe devolver
la cadena "desconocido".

No utilices memoria dinámica, ciclos
innecesarios ni estructuras auxiliares.

Garantiza una complejidad temporal O(1)
y una complejidad espacial O(1).

Salida:
Entrega únicamente código modular en C
y su análisis de complejidad.

No incluyas la función main().

Respeta las firmas del contrato original
y permite la compilación mediante GCC
con -Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion08.h"

/* Determinar el tipo resultante de una operacion. */
Tipo promover(Tipo a, Tipo b) {

    /* Propagar errores semanticos. */
    if (a == TIPO_ERROR || b == TIPO_ERROR) {
        return TIPO_ERROR;
    }

    /* Devolver el tipo de mayor rango. */
    return (a > b) ? a : b;
}

/* Determinar si una conversion puede perder datos. */
int hay_perdida(Tipo destino, Tipo origen) {

    /* Evitar comparar tipos que representan errores. */
    if (destino == TIPO_ERROR || origen == TIPO_ERROR) {
        return 0;
    }

    /* Verificar si el destino tiene menor rango. */
    return destino < origen;
}

/* Obtener el nombre legible de un tipo. */
const char *nombre_tipo(Tipo t) {

    switch (t) {

        case TIPO_ERROR:
            return "error";

        case TIPO_CHAR:
            return "char";

        case TIPO_INT:
            return "int";

        case TIPO_FLOAT:
            return "float";

        default:
            return "desconocido";
    }
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Mezcla de tipos enteros y flotantes

### Salida del harness
```text
=== AUDITORIA SESION 08 - Reglas de promocion y perdida ===
Caso                               esperado:              obtenido:              resultado
[ 1] promover(CHAR,INT)                 esperado: int          obtenido: int          OK
[ 2] promover(INT,FLOAT)                esperado: float        obtenido: float        OK
[ 3] promover(FLOAT,FLOAT)              esperado: float        obtenido: float        OK
[ 4] promover(ERROR,INT)                esperado: error        obtenido: error        OK
[ 5] hay_perdida(CHAR,INT)              esperado: 1            obtenido: 1            OK
[ 6] hay_perdida(INT,CHAR)              esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion08.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
