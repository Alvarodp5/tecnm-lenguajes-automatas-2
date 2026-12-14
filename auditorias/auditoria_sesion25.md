# Bitácora de Requerimientos y Auditoría IA — Sesión 25
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Control de Flujo: Bucles while y for  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot 
**Matrícula:** 24531397 
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Estructura de ciclo en instrucciones TAC  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue representar correctamente las estructuras repetitivas while y for mediante instrucciones de código de tres direcciones (TAC), utilizando etiquetas y saltos que permitan repetir un conjunto de instrucciones mientras se cumpla una condición.

Fue necesario comprender que cada ciclo requiere dos etiquetas diferentes: una para identificar el inicio de la repetición y otra para representar la salida del ciclo cuando la condición sea falsa.

En el caso del ciclo for, también fue necesario colocar correctamente la inicialización y la actualización del iterador. La actualización debe aparecer antes del salto de regreso para permitir que la condición pueda cambiar durante la ejecución.

Otra dificultad fue controlar la capacidad del arreglo bidimensional utilizado para almacenar las instrucciones. Para evitar escrituras fuera de los límites, se incorporaron validaciones de capacidad, punteros NULL y longitud de las cadenas.

También se utilizó un contador de etiquetas para evitar que dos ciclos diferentes compartieran los mismos identificadores.

Esta práctica permitió comprender cómo un compilador transforma estructuras repetitivas de alto nivel en instrucciones de bajo nivel mediante condiciones, etiquetas y saltos.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Garantía de actualización de iterador |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de generación
de código intermedio para un compilador
utilizando lenguaje C, GCC y Google Colab.

Necesito representar estructuras repetitivas
while y for mediante instrucciones TAC.

Rol:
Actúa como ingeniero de software especializado
en compiladores, generación de código
intermedio y estructuras de control.

Especificación:
Respeta el contrato de api_sesion25.h.

Implementa las siguientes funciones:

void emitir_while(
    char lineas[][64],
    int max,
    int *n,
    const char *cond,
    int *etiquetas
);

void emitir_for(
    char lineas[][64],
    int max,
    int *n,
    const char *inicio,
    const char *cond,
    const char *post,
    int *etiquetas
);

Las funciones deben:

1. Validar los punteros recibidos.
2. Verificar la capacidad del arreglo.
3. Generar dos etiquetas únicas por ciclo.
4. Emitir una etiqueta de inicio.
5. Utilizar IFFALSE para salir del ciclo.
6. Generar un GOTO hacia el inicio.
7. Emitir una etiqueta de salida.
8. Colocar la inicialización del for
   antes de la etiqueta de inicio.
9. Colocar la actualización del iterador
   antes del GOTO de regreso.
10. Omitir la inicialización o actualización
    cuando sus argumentos sean NULL.
11. Evitar el truncamiento de instrucciones.
12. Evitar el desbordamiento del contador
    de etiquetas.
13. Actualizar el contador de instrucciones.
14. No modificar la salida si los argumentos
    o la capacidad son inválidos.

Ejemplo de while:

L0:
IFFALSE a < b GOTO L1
GOTO L0
L1:

Ejemplo de for:

i = 0
L0:
IFFALSE i < 10 GOTO L1
i = i + 1
GOTO L0
L1:

Salida:
Entrega únicamente código modular en C
y su análisis de complejidad.

No incluyas la función main().
No utilices memoria dinámica.
Utiliza bibliotecas estándar.
Respeta las firmas originales.

El código debe compilar mediante GCC
con -Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion25.h"
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Funcion auxiliar para generar ciclos. */
static void generar_ciclo(char lineas[][64],
                          int max, int *n,
                          const char *inicio,
                          const char *cond,
                          const char *post,
                          int *etiquetas) {

    /* Validar punteros. */
    if (!lineas || !n || !cond || !etiquetas)
        return;

    /* Validar los limites del arreglo. */
    if (max < 0 || *n < 0 || *n > max)
        return;

    /* Evitar desbordamiento de etiquetas. */
    if (*etiquetas < 0 ||
        *etiquetas > INT_MAX - 2)
        return;

    /* Calcular las instrucciones necesarias. */
    int cantidad = 4 + (inicio != NULL)
                     + (post != NULL);

    if (max - *n < cantidad)
        return;

    /* Arreglo auxiliar para generar el TAC. */
    char aux[6][64] = {{0}};

    int k = 0;
    int r;

    /* Reservar identificadores de etiquetas. */
    int entrada = *etiquetas;
    int salida = entrada + 1;

    /* Generar inicializacion si existe. */
    if (inicio) {

        r = snprintf(aux[k++], 64,
                     "%s", inicio);

        if (r < 0 || r >= 64)
            return;
    }

    /* Generar etiqueta de inicio. */
    snprintf(aux[k++], 64,
             "L%d:", entrada);

    /* Generar condicion de salida. */
    r = snprintf(aux[k++], 64,
                 "IFFALSE %s GOTO L%d",
                 cond, salida);

    if (r < 0 || r >= 64)
        return;

    /* Generar actualizacion del iterador. */
    if (post) {

        r = snprintf(aux[k++], 64,
                     "%s", post);

        if (r < 0 || r >= 64)
            return;
    }

    /* Generar salto de regreso. */
    snprintf(aux[k++], 64,
             "GOTO L%d", entrada);

    /* Generar etiqueta de salida. */
    snprintf(aux[k++], 64,
             "L%d:", salida);

    /* Copiar las instrucciones generadas. */
    for (int i = 0; i < k; i++) {

        memcpy(lineas[*n + i],
               aux[i], 64);
    }

    /* Actualizar los contadores. */
    *n += k;
    *etiquetas += 2;
}

/* Generar estructura while. */
void emitir_while(char lineas[][64],
                  int max,
                  int *n,
                  const char *cond,
                  int *etiquetas) {

    generar_ciclo(lineas, max, n,
                  NULL, cond, NULL,
                  etiquetas);
}

/* Generar estructura for. */
void emitir_for(char lineas[][64],
                int max,
                int *n,
                const char *inicio,
                const char *cond,
                const char *post,
                int *etiquetas) {

    generar_ciclo(lineas, max, n,
                  inicio, cond, post,
                  etiquetas);
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Bucles anidados y condiciones de parada

### Salida del harness
```text
=== AUDITORIA SESION 25 - Esqueleto TAC de while y for ===
Caso                               esperado:              obtenido:              resultado
[ 1] while: marca de inicio             esperado: L0:          obtenido: L0:          OK
[ 2] while: condicion
     esperado: IFFALSE a < b GOTO L1
     obtenido: IFFALSE a < b GOTO L1
     -> OK
[ 3] dos ciclos sin colision            esperado: L2:          obtenido: L2:          OK
[ 4] for: inicializacion                esperado: i = 0        obtenido: i = 0        OK
[ 5] for: actualizacion                 esperado: i = i + 1    obtenido: i = i + 1    OK
[ 6] for sin post (NULL)                esperado: 5            obtenido: 5            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion25.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
