# Bitácora de Requerimientos y Auditoría IA — Sesión 24
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Control de Flujo: Sentencia if-else  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot 
**Matrícula:** 24531397
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Saltos condicionales y evaluación booleana  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue comprender cómo traducir expresiones booleanas compuestas en instrucciones de código intermedio, utilizando saltos condicionales que permitan controlar el flujo de ejecución de un programa.

Fue necesario identificar las diferencias entre los operadores lógicos AND y OR, debido a que cada uno requiere una estrategia diferente para determinar cuándo debe realizarse un salto.

Para el operador AND se utilizó la instrucción IFFALSE, mientras que para el operador OR se utilizó IFTRUE. Esto permite representar el principio de cortocircuito lógico, evitando evaluar el segundo operando durante la ejecución cuando el primero es suficiente para determinar el resultado.

Otra dificultad fue controlar la capacidad del arreglo bidimensional donde se almacenan las instrucciones generadas. Cada fila dispone de 64 caracteres, por lo que fue necesario utilizar snprintf() para limitar la escritura.

También se incorporaron validaciones para detectar punteros NULL, operadores desconocidos y capacidades insuficientes.

Esta práctica permitió comprender cómo un compilador transforma condiciones booleanas en instrucciones de salto que posteriormente pueden utilizarse para implementar estructuras de control como if, if-else y ciclos repetitivos.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Cortocircuito lógico en expresiones |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de generación
de código intermedio para un compilador
utilizando lenguaje C, GCC y Google Colab.

Necesito representar expresiones booleanas
mediante instrucciones de salto condicional.

Rol:
Actúa como ingeniero de software especializado
en compiladores, código TAC, operadores
lógicos y estructuras de control.

Especificación:
Respeta el contrato de api_sesion24.h.

Implementa la siguiente función:

int emitir_condicion(
    char lineas[][64],
    int max,
    const char *a,
    const char *b,
    char op,
    const char *etiqueta
);

La función debe:

1. Validar el arreglo de salida.
2. Verificar que max sea mayor que cero.
3. Validar el primer operando y la etiqueta.
4. Aceptar los operadores '&' y '|'.
5. Utilizar IFFALSE para el operador AND.
6. Utilizar IFTRUE para el operador OR.
7. Generar una instrucción por operando.
8. Generar una sola instrucción cuando
   el segundo operando sea NULL.
9. Utilizar la misma etiqueta de destino.
10. Respetar la capacidad de 64 caracteres
    de cada fila del arreglo.
11. Utilizar snprintf para limitar
    las escrituras.
12. Retornar la cantidad de instrucciones
    generadas.
13. Retornar 0 cuando los argumentos
    sean inválidos o falten filas.

Ejemplo para AND:

a && b

IFFALSE a GOTO L9
IFFALSE b GOTO L9

Ejemplo para OR:

a || b

IFTRUE a GOTO L9
IFTRUE b GOTO L9

Ejemplo de condición simple:

IFFALSE a GOTO L0

Salida:
Entrega únicamente código modular en C
y su análisis de complejidad.

No incluyas la función main().
No utilices memoria dinámica.
No utilices bibliotecas externas.
Respeta la firma original del contrato.

El código debe compilar mediante GCC
con -Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion24.h"
#include <stdio.h>

int emitir_condicion(char lineas[][64],
                     int max,
                     const char *a,
                     const char *b,
                     char op,
                     const char *etiqueta) {

    /* Validar los argumentos recibidos. */
    if (lineas == NULL || a == NULL ||
        etiqueta == NULL || max <= 0) {
        return 0;
    }

    /* Determinar la cantidad de instrucciones. */
    int cantidad = (b == NULL) ? 1 : 2;

    /* Verificar la capacidad del arreglo. */
    if (max < cantidad) {
        return 0;
    }

    const char *instruccion;

    /* Seleccionar el salto correspondiente. */
    if (op == '&') {
        instruccion = "IFFALSE";

    } else if (op == '|') {
        instruccion = "IFTRUE";

    } else {
        return 0;
    }

    /* Generar el salto del primer operando. */
    snprintf(lineas[0], 64, "%s %s GOTO %s",
             instruccion, a, etiqueta);

    /* Generar el segundo salto si existe. */
    if (b != NULL) {
        snprintf(lineas[1], 64, "%s %s GOTO %s",
                 instruccion, b, etiqueta);
    }

    /* Retornar las instrucciones generadas. */
    return cantidad;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Condiciones compuestas con AND y OR

### Salida del harness
```text
=== AUDITORIA SESION 24 - Saltos condicionales con cortocircuito ===
Caso                               esperado:              obtenido:              resultado
[ 1] a && b (primer salto)
     esperado: IFFALSE a GOTO L9
     obtenido: IFFALSE a GOTO L9
     -> OK
[ 2] a && b (segundo salto)
     esperado: IFFALSE b GOTO L9
     obtenido: IFFALSE b GOTO L9
     -> OK
[ 3] a && b (dos saltos)                esperado: 2            obtenido: 2            OK
[ 4] a || b (primer salto)
     esperado: IFTRUE a GOTO L9
     obtenido: IFTRUE a GOTO L9
     -> OK
[ 5] a || b (segundo salto)
     esperado: IFTRUE b GOTO L9
     obtenido: IFTRUE b GOTO L9
     -> OK
[ 6] condicion simple (b NULL)
     esperado: IFFALSE a GOTO L0
     obtenido: IFFALSE a GOTO L0
     -> OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion24.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
