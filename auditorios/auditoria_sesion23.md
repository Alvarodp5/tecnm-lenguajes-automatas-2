# Bitácora de Requerimientos y Auditoría IA — Sesión 23
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Etiquetas y Saltos Incondicionales  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot
**Matrícula:** 24531397  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Generador de etiquetas e instrucciones goto  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue implementar un mecanismo que permitiera generar etiquetas únicas y consecutivas para controlar el flujo de ejecución dentro del código intermedio de un compilador.

Fue necesario comprender cómo utilizar un contador mediante punteros para generar identificadores como L0, L1, L2 y L3, evitando que diferentes instrucciones utilizaran accidentalmente la misma etiqueta.

Otra dificultad fue diferenciar la representación de una instrucción de salto incondicional GOTO L2 de una marca de destino L2:. Aunque ambas utilizan el mismo identificador, cada una cumple una función diferente dentro del flujo de control.

Respecto a la seguridad de memoria, fue necesario validar los punteros recibidos, comprobar la capacidad del buffer y evitar el procesamiento de etiquetas NULL.

Para resolver estas dificultades, se utilizó la función snprintf(), que permite construir cadenas de caracteres respetando la capacidad del almacenamiento disponible.

También se incorporó una validación para evitar la generación de etiquetas con contadores negativos.

Esta práctica permitió comprender cómo los compiladores representan los saltos incondicionales y cómo estos sirven como fundamento para implementar estructuras de control como if, else, while y for.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Trazabilidad del flujo de control |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de generación
de código intermedio para un compilador
utilizando lenguaje C, Google Colab y GCC.

Necesito implementar funciones que permitan
generar etiquetas únicas y representar
saltos incondicionales dentro del código TAC.

Rol:
Actúa como ingeniero de software especializado
en compiladores, punteros, generación de
código intermedio y flujo de control.

Especificación:
Respeta el contrato de api_sesion23.h.

Implementa las siguientes funciones:

void nueva_etiqueta(
    char *dst,
    int cap,
    int *contador
);

void emitir_flujo(
    char *dst,
    int cap,
    const char *etiqueta,
    int es_salto
);

La función nueva_etiqueta debe:

1. Validar el buffer de salida.
2. Verificar que la capacidad sea positiva.
3. Validar el puntero contador.
4. Rechazar contadores negativos.
5. Generar etiquetas con el formato LN.
6. Utilizar el valor actual del contador.
7. Incrementar el contador después de generar
   la etiqueta.
8. Utilizar snprintf para limitar la escritura.
9. Evitar el uso de variables globales.

Ejemplos:

contador = 0  -> L0
contador = 5  -> L5
contador = 10 -> L10

La función emitir_flujo debe:

1. Validar el buffer de salida.
2. Verificar la capacidad disponible.
3. Generar una cadena vacía si la etiqueta
   recibida es NULL.
4. Si es_salto es distinto de cero, generar:

   GOTO L2

5. Si es_salto es igual a cero, generar:

   L2:

6. Respetar las mayúsculas, espacios
   y caracteres establecidos.
7. Evitar escrituras fuera del buffer.
8. Conservar el identificador de la etiqueta.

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
#include "api_sesion23.h"
#include <stdio.h>

/* Generar una etiqueta consecutiva. */
void nueva_etiqueta(char *dst,
                    int cap,
                    int *contador) {

    /* Validar el buffer de salida. */
    if (dst == NULL || cap <= 0) {
        return;
    }

    /* Inicializar una cadena vacia. */
    dst[0] = '\0';

    /* Validar el contador recibido. */
    if (contador == NULL || *contador < 0) {
        return;
    }

    /* Obtener el valor actual del contador. */
    int actual = *contador;

    /* Generar el nombre de la etiqueta. */
    snprintf(dst, (size_t)cap, "L%d", actual);

    /* Incrementar el contador. */
    *contador = actual + 1;
}

/* Generar una instruccion de flujo de control. */
void emitir_flujo(char *dst,
                  int cap,
                  const char *etiqueta,
                  int es_salto) {

    /* Validar el buffer de salida. */
    if (dst == NULL || cap <= 0) {
        return;
    }

    /* Inicializar una cadena vacia. */
    dst[0] = '\0';

    /* Validar la etiqueta recibida. */
    if (etiqueta == NULL) {
        return;
    }

    /* Determinar el formato de la instruccion. */
    const char *prefijo = es_salto ? "GOTO " : "";
    const char *sufijo = es_salto ? "" : ":";

    /* Construir la instruccion de flujo. */
    snprintf(dst, (size_t)cap, "%s%.20s%s",
             prefijo, etiqueta, sufijo);
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Saltos adelante y atrás estructurados

### Salida del harness
```text
=== AUDITORIA SESION 23 - Etiquetas y saltos incondicionales ===
Caso                               esperado:              obtenido:              resultado
[ 1] nueva_etiqueta(L0)                 esperado: L0           obtenido: L0           OK
[ 2] nueva_etiqueta(L5)                 esperado: L5           obtenido: L5           OK
[ 3] emitir_flujo(GOTO L2)              esperado: GOTO L2      obtenido: GOTO L2      OK
[ 4] emitir_flujo(marca L2)             esperado: L2:          obtenido: L2:          OK
[ 5] emitir_flujo(NULL)                 esperado:              obtenido:              OK
[ 6] nueva_etiqueta(L10)                esperado: L10          obtenido: L10          OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion23.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
