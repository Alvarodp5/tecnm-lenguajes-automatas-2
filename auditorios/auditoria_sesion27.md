# Bitácora de Requerimientos y Auditoría IA — Sesión 27
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Indexación de Arreglos en TAC  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot
**Matrícula:** 24531397
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Cálculo de desplazamientos base + offset  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue comprender cómo transformar el acceso a un arreglo de una o dos dimensiones en instrucciones de código de tres direcciones (TAC), calculando correctamente el desplazamiento de cada elemento respecto a su dirección base.

Fue necesario identificar que el índice de un arreglo no representa directamente una dirección de memoria, sino que debe multiplicarse por el tamaño en bytes del tipo de dato almacenado.

En los arreglos bidimensionales, la dificultad fue convertir los dos índices en una sola posición lineal antes de calcular el desplazamiento correspondiente.

También fue necesario administrar correctamente los temporales, debido a que cada operación intermedia necesita un identificador diferente para evitar sobrescribir resultados anteriores.

Para prevenir problemas de memoria, se incorporaron validaciones de punteros NULL, comprobaciones de capacidad, protección contra desbordamientos del contador de temporales y verificaciones de longitud de las instrucciones generadas.

Esta práctica permitió comprender cómo un compilador transforma los accesos a arreglos en operaciones aritméticas y lecturas indexadas que posteriormente pueden traducirse a lenguaje ensamblador.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Aplanado de direcciones unidimensionales |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un modulo de generacion
de codigo intermedio para un compilador
utilizando lenguaje C, GCC y Google Colab.

Necesito representar accesos a arreglos
unidimensionales y bidimensionales mediante
instrucciones de codigo de tres direcciones.

Rol:
Actua como ingeniero de software especializado
en compiladores, administracion de memoria,
arreglos y generacion de codigo intermedio.

Especificacion:
Respeta el contrato de api_sesion27.h.

Implementa las siguientes funciones:

int emitir_acceso(
    char lineas[][64],
    int max,
    const char *base,
    const char *indice,
    int ancho,
    int *temporales
);

int emitir_acceso_2d(
    char lineas[][64],
    int max,
    const char *base,
    const char *i,
    const char *j,
    int filas,
    int ancho,
    int *temporales
);

Las funciones deben:

1. Validar los punteros recibidos.
2. Verificar la capacidad del arreglo.
3. Rechazar anchos menores o iguales a cero.
4. Rechazar dimensiones invalidas.
5. Multiplicar el indice por el ancho.
6. Generar temporales consecutivos y unicos.
7. Generar la lectura indexada del arreglo.
8. Utilizar la formula i * filas + j
   establecida por el contrato oficial.
9. Generar dos instrucciones para arreglos 1D.
10. Generar cuatro instrucciones para arreglos 2D.
11. Evitar el desbordamiento de temporales.
12. Detectar instrucciones demasiado largas.
13. Actualizar el contador de temporales.
14. Retornar la cantidad de instrucciones.
15. Retornar cero cuando exista un error.
16. Evitar modificaciones parciales de la salida.

Ejemplo de arreglo unidimensional:

_t0 = i * 4
_t1 = A[_t0]

Ejemplo de arreglo bidimensional:

_t0 = i * 3
_t1 = _t0 + j
_t2 = _t1 * 4
_t3 = M[_t2]

Salida:
Entrega unicamente codigo modular en C
y su analisis de complejidad.

No incluyas la funcion main().
No utilices memoria dinamica.
No utilices bibliotecas externas.
Respeta las firmas originales del contrato.

El codigo debe compilar mediante GCC
con -Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion27.h"
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Validar los argumentos recibidos. */
static int validar(char lineas[][64], int max,
                   const char *base, int ancho,
                   int *temporales, int necesarias) {

    return lineas != NULL &&
           base != NULL &&
           temporales != NULL &&
           ancho > 0 &&
           max >= necesarias &&
           *temporales >= 0 &&
           *temporales <= INT_MAX - necesarias;
}

/* Guardar las instrucciones generadas. */
static int guardar(char lineas[][64],
                   char aux[][64], int resultados[],
                   int cantidad, int *temporales) {

    /* Comprobar errores y truncamientos. */
    for (int k = 0; k < cantidad; k++) {

        if (resultados[k] < 0 ||
            resultados[k] >= 64)
            return 0;
    }

    /* Copiar las instrucciones al arreglo principal. */
    for (int k = 0; k < cantidad; k++) {

        memcpy(lineas[k], aux[k], 64);
    }

    /* Actualizar el contador de temporales. */
    *temporales += cantidad;

    return cantidad;
}

/* Generar acceso a un arreglo unidimensional. */
int emitir_acceso(char lineas[][64], int max,
                  const char *base, const char *indice,
                  int ancho, int *temporales) {

    if (!indice ||
        !validar(lineas, max, base, ancho,
                 temporales, 2))
        return 0;

    int t = *temporales;

    char aux[2][64] = {{0}};
    int r[2];

    /* Calcular el desplazamiento. */
    r[0] = snprintf(aux[0], 64,
                    "_t%d = %s * %d",
                    t, indice, ancho);

    /* Generar la lectura indexada. */
    r[1] = snprintf(aux[1], 64,
                    "_t%d = %s[_t%d]",
                    t + 1, base, t);

    return guardar(lineas, aux, r,
                   2, temporales);
}

/* Generar acceso a un arreglo bidimensional. */
int emitir_acceso_2d(char lineas[][64], int max,
                     const char *base, const char *i,
                     const char *j, int filas,
                     int ancho, int *temporales) {

    if (!i || !j || filas <= 0 ||
        !validar(lineas, max, base, ancho,
                 temporales, 4))
        return 0;

    int t = *temporales;

    char aux[4][64] = {{0}};
    int r[4];

    /* Multiplicar el primer indice. */
    r[0] = snprintf(aux[0], 64,
                    "_t%d = %s * %d",
                    t, i, filas);

    /* Calcular la posicion lineal. */
    r[1] = snprintf(aux[1], 64,
                    "_t%d = _t%d + %s",
                    t + 1, t, j);

    /* Calcular el desplazamiento en bytes. */
    r[2] = snprintf(aux[2], 64,
                    "_t%d = _t%d * %d",
                    t + 2, t + 1, ancho);

    /* Generar la lectura del elemento. */
    r[3] = snprintf(aux[3], 64,
                    "_t%d = %s[_t%d]",
                    t + 3, base, t + 2);

    return guardar(lineas, aux, r,
                   4, temporales);
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Arreglos multidimensionales en TAC

### Salida del harness
```text
=== AUDITORIA SESION 27 - Desplazamientos para arreglos 1D y 2D ===
Caso                               esperado:              obtenido:              resultado
[ 1] 1D: i * 4                          esperado: _t0 = i * 4  obtenido: _t0 = i * 4  OK
[ 2] 1D: A[_t0]                         esperado: _t1 = A[_t0] obtenido: _t1 = A[_t0] OK
[ 3] 2D: i * 3                          esperado: _t0 = i * 3  obtenido: _t0 = i * 3  OK
[ 4] 2D: offset por ancho
     esperado: _t2 = _t1 * 4
     obtenido: _t2 = _t1 * 4
     -> OK
[ 5] 2D: M[_t2]                         esperado: _t3 = M[_t2] obtenido: _t3 = M[_t2] OK
[ 6] base NULL (sin acceso)             esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion27.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
