# Bitácora de Requerimientos y Auditoría IA — Sesión 18
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Arreglos y Verificación de Límites  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot
**Matrícula:** 24531397 
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Cálculo de tamaño de arreglo en memoria  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue implementar un mecanismo que permitiera calcular correctamente la cantidad de memoria necesaria para almacenar un arreglo, considerando el tipo de dato y su número de elementos.

Fue necesario utilizar el operador sizeof() para determinar el tamaño correspondiente a cada tipo de dato, debido a que no todos los tipos ocupan la misma cantidad de bytes en memoria.

Otro problema importante fue evitar el desbordamiento aritmético al multiplicar el tamaño de un elemento por una cantidad demasiado grande de elementos. Para solucionar este problema, se incorporó una validación utilizando la constante LONG_MAX.

También fue necesario comprobar que los índices se encontraran dentro de los límites permitidos del arreglo, considerando que la indexación comienza desde cero y termina en la posición correspondiente al número de elementos menos uno.

Se incorporaron validaciones para detectar tipos desconocidos, punteros NULL, dimensiones negativas, arreglos vacíos e índices fuera de rango.

Esta práctica permitió comprender cómo un compilador calcula el espacio necesario para almacenar arreglos y cómo puede prevenir accesos fuera de los límites de memoria mediante verificaciones semánticas.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Indexación entera no negativa |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de análisis
semántico para un compilador en lenguaje C,
utilizando Google Colab y GCC.

El módulo debe calcular la cantidad de memoria
necesaria para almacenar arreglos y comprobar
que los índices se encuentren dentro de los
límites permitidos.

Rol:
Actúa como ingeniero de software especializado
en sistemas, compiladores, administración
de memoria y validación de arreglos.

Especificación:
Implementa las siguientes funciones respetando
el contrato api_sesion18.h:

long bytes_arreglo(
    const char *tipo,
    int elementos
);

int indice_en_rango(
    int indice,
    int elementos
);

La función bytes_arreglo debe:

1. Validar que el tipo recibido no sea NULL.

2. Rechazar cantidades negativas de elementos.

3. Reconocer los siguientes tipos:

   char
   short
   int
   float
   double
   puntero

4. Utilizar sizeof() para determinar el
   tamaño de cada tipo de dato.

5. Utilizar sizeof(void *) para calcular
   el tamaño de un puntero.

6. Rechazar tipos de datos desconocidos.

7. Devolver cero cuando un arreglo de
   tipo válido tenga cero elementos.

8. Calcular el tamaño total multiplicando
   el ancho del tipo por los elementos.

9. Prevenir desbordamientos aritméticos
   utilizando LONG_MAX.

10. Devolver -1 cuando los argumentos
    sean inválidos o exista desbordamiento.

La función indice_en_rango debe:

1. Rechazar arreglos con cero elementos.

2. Rechazar dimensiones negativas.

3. Rechazar índices negativos.

4. Aceptar índices mayores o iguales a cero
   y menores que el número de elementos.

5. Rechazar el índice igual al número
   total de elementos.

6. Devolver 1 cuando el índice sea válido.

7. Devolver 0 cuando el índice sea inválido.

Salida:
Entrega únicamente código modular en C
y su análisis de complejidad temporal
y espacial.

No incluyas la función main().

No utilices memoria dinámica ni bibliotecas
externas no estándar.

Respeta las firmas del contrato original
y permite la compilación mediante GCC
con -Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion18.h"
#include <string.h>
#include <limits.h>

/* Calcular el tamano total de un arreglo. */
long bytes_arreglo(const char *tipo, int elementos) {

    long ancho;

    /* Validar los argumentos recibidos. */
    if (tipo == NULL || elementos < 0) {
        return -1;
    }

    /* Determinar el tamano del tipo de dato. */
    if (strcmp(tipo, "char") == 0) {

        ancho = sizeof(char);

    } else if (strcmp(tipo, "short") == 0) {

        ancho = sizeof(short);

    } else if (strcmp(tipo, "int") == 0) {

        ancho = sizeof(int);

    } else if (strcmp(tipo, "float") == 0) {

        ancho = sizeof(float);

    } else if (strcmp(tipo, "double") == 0) {

        ancho = sizeof(double);

    } else if (strcmp(tipo, "puntero") == 0) {

        ancho = sizeof(void *);

    } else {

        return -1;
    }

    /* Un arreglo vacio ocupa cero bytes. */
    if (elementos == 0) {
        return 0;
    }

    /* Prevenir desbordamientos aritmeticos. */
    if ((long)elementos > LONG_MAX / ancho) {
        return -1;
    }

    /* Calcular el total de bytes. */
    return ancho * elementos;
}

/* Verificar que un indice sea valido. */
int indice_en_rango(int indice, int elementos) {

    /* Rechazar dimensiones invalidas. */
    if (elementos <= 0) {
        return 0;
    }

    /* Comprobar los limites del arreglo. */
    return indice >= 0 && indice < elementos;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Límites estáticos y dimensiones inválidas

### Salida del harness
```text
=== AUDITORIA SESION 18 - Tamano de arreglo y limites ===
Caso                               esperado:              obtenido:              resultado
[ 1] int[10]                            esperado: 40           obtenido: 40           OK
[ 2] double[3]                          esperado: 24           obtenido: 24           OK
[ 3] int[-4]                            esperado: -1           obtenido: -1           OK
[ 4] indice 0 de 5                      esperado: 1            obtenido: 1            OK
[ 5] indice 5 de 5                      esperado: 0            obtenido: 0            OK
[ 6] indice negativo                    esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion18.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
