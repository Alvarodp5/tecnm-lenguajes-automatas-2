# Bitácora de Requerimientos y Auditoría IA — Sesión 26
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** TAC para Llamadas a Funciones  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot 
**Matrícula:** 24531397
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Instrucciones param, call y return  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue comprender cómo representar las llamadas a funciones mediante instrucciones de código de tres direcciones (TAC), respetando el orden de los argumentos y almacenando correctamente los valores retornados.

Fue necesario identificar que cada argumento debe generar una instrucción PARAM, seguida de una instrucción CALL que indique el nombre de la función y la cantidad de argumentos recibidos.

Otra dificultad fue representar llamadas anidadas, como f(g(x)), debido a que primero debe generarse la llamada a la función interna y posteriormente utilizar su resultado como argumento de la función externa.

También fue necesario considerar funciones que no reciben argumentos o que no necesitan almacenar un valor de retorno.

Para evitar problemas de memoria, se utilizaron validaciones de punteros NULL, comprobaciones de capacidad del arreglo y la función snprintf() para limitar la escritura de caracteres.

Esta práctica permitió comprender cómo un compilador organiza las llamadas a funciones, administra los resultados temporales y representa las instrucciones de retorno dentro del código intermedio.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Convención de paso de argumentos TAC |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de generación
de código intermedio para un compilador
utilizando lenguaje C, GCC y Google Colab.

Necesito representar llamadas a funciones
mediante instrucciones PARAM, CALL y RETURN.

Rol:
Actúa como ingeniero de software especializado
en compiladores, código de tres direcciones,
manejo de memoria y llamadas a funciones.

Especificación:
Respeta el contrato de api_sesion26.h.

Implementa las siguientes funciones:

int emitir_llamada(
    char lineas[][64],
    int max,
    int *n,
    const char *funcion,
    const char *a1,
    const char *a2,
    const char *resultado
);

void emitir_return(
    char *dst,
    int cap,
    const char *valor
);

Las funciones deben:

1. Validar los punteros indispensables.
2. Verificar la capacidad del arreglo.
3. Generar un PARAM por cada argumento
   diferente de NULL.
4. Conservar el orden de los argumentos.
5. Calcular la cantidad real de parámetros.
6. Generar la instrucción CALL.
7. Almacenar el resultado en un temporal
   cuando resultado sea diferente de NULL.
8. Permitir llamadas sin argumentos.
9. Permitir llamadas sin asignación.
10. Permitir la representación de llamadas
    anidadas mediante temporales diferentes.
11. Generar RETURN con valor o sin valor.
12. Detectar instrucciones demasiado largas.
13. Evitar escrituras fuera de los límites.
14. Actualizar el contador de instrucciones.
15. Retornar la cantidad de líneas generadas.
16. Retornar cero cuando la llamada no
    pueda generarse correctamente.

Ejemplo de llamada:

PARAM x
PARAM y
_t0 = CALL f, 2

Ejemplo de llamada anidada:

PARAM x
_t0 = CALL g, 1
PARAM _t0
_t1 = CALL f, 1

Ejemplo sin argumentos:

_t0 = CALL p, 0

Ejemplo sin asignación:

CALL mostrar, 0

Ejemplo de retorno:

RETURN _t0

Salida:
Entrega únicamente código modular en C
y su análisis de complejidad.

No incluyas la función main().
No utilices memoria dinámica.
No utilices bibliotecas externas.
Respeta las firmas originales del contrato.

El código debe compilar mediante GCC
con -Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion26.h"
#include <stdio.h>
#include <string.h>

/* Generar instrucciones de llamada. */
int emitir_llamada(char lineas[][64], int max,
                   int *n, const char *funcion,
                   const char *a1, const char *a2,
                   const char *resultado) {

    /* Validar los punteros indispensables. */
    if (!lineas || !n || !funcion)
        return 0;

    /* Validar los limites del arreglo. */
    if (max < 0 || *n < 0 || *n > max)
        return 0;

    /* Organizar los argumentos recibidos. */
    const char *args[2] = {a1, a2};

    /* Calcular la cantidad de argumentos. */
    int cantidad = (a1 != NULL) + (a2 != NULL);

    int necesarias = cantidad + 1;

    /* Verificar la capacidad disponible. */
    if (max - *n < necesarias)
        return 0;

    /* Arreglo auxiliar de instrucciones. */
    char aux[3][64] = {{0}};

    int k = 0;

    /* Generar las instrucciones PARAM. */
    for (int i = 0; i < 2; i++) {

        if (args[i] != NULL) {

            int r = snprintf(aux[k], 64,
                             "PARAM %s", args[i]);

            if (r < 0 || r >= 64)
                return 0;

            k++;
        }
    }

    /* Generar CALL con o sin asignacion. */
    int r = resultado != NULL

        ? snprintf(aux[k], 64,
                   "%s = CALL %s, %d",
                   resultado, funcion, cantidad)

        : snprintf(aux[k], 64,
                   "CALL %s, %d",
                   funcion, cantidad);

    /* Detectar errores de escritura. */
    if (r < 0 || r >= 64)
        return 0;

    k++;

    /* Copiar las instrucciones generadas. */
    for (int i = 0; i < k; i++) {

        memcpy(lineas[*n + i],
               aux[i], 64);
    }

    /* Actualizar el contador. */
    *n += k;

    return k;
}

/* Generar una instruccion de retorno. */
void emitir_return(char *dst, int cap,
                   const char *valor) {

    /* Validar el buffer de salida. */
    if (!dst || cap <= 0)
        return;

    /* Generar RETURN con o sin valor. */
    int r = valor != NULL

        ? snprintf(dst, cap,
                   "RETURN %s", valor)

        : snprintf(dst, cap, "RETURN");

    /* Limpiar la salida si existe un error. */
    if (r < 0 || r >= cap)
        dst[0] = '\0';
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Llamadas anidadas f(g(x))

### Salida del harness
```text
=== AUDITORIA SESION 26 - Llamadas, parametros y retorno ===
Caso                               esperado:              obtenido:              resultado
[ 1] PARAM x                            esperado: PARAM x      obtenido: PARAM x      OK
[ 2] PARAM y                            esperado: PARAM y      obtenido: PARAM y      OK
[ 3] CALL con dos argumentos
     esperado: _t0 = CALL f, 2
     obtenido: _t0 = CALL f, 2
     -> OK
[ 4] llamada anidada f(g(x))
     esperado: _t1 = CALL f, 1
     obtenido: _t1 = CALL f, 1
     -> OK
[ 5] CALL sin argumentos
     esperado: _t0 = CALL p, 0
     obtenido: _t0 = CALL p, 0
     -> OK
[ 6] RETURN con valor                   esperado: RETURN _t0   obtenido: RETURN _t0   OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion26.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
