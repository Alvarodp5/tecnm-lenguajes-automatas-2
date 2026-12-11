# Bitácora de Requerimientos y Auditoría IA — Sesión 38
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Enlace y Creación de Binarios ELF  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot
**Matrícula:** 24531397
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Llamada a ensamblador as y enlazador gcc  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue comprender cómo el sistema operativo interpreta el valor de retorno de una función main() y cómo el enlazador identifica los símbolos que todavía no tienen una definición.

Identifiqué que el código de salida de un programa en Linux está limitado a ocho bits cuando el programa termina normalmente. Esto significa que solamente puede representar valores entre 0 y 255, incluso cuando la función main() devuelve un número mayor o negativo.

Para resolver esta situación, utilicé una máscara de bits mediante el operador & y el valor hexadecimal 0xFF, permitiendo conservar únicamente los ocho bits menos significativos.

Otra dificultad fue recorrer una tabla de símbolos sin utilizar arreglos adicionales ni reservar memoria dinámica. Fue necesario identificar correctamente dónde comienza y termina cada símbolo, considerando los espacios y el final de la cadena.

También fue importante diferenciar los símbolos terminados en :U, que representan referencias indefinidas, de los terminados en :T, que representan símbolos definidos en la sección de código.

Para evitar errores de memoria, incorporé una validación de punteros nulos y una comprobación del límite máximo del contador mediante INT_MAX.

Esta práctica me permitió comprender mejor el funcionamiento del enlazador, la resolución de símbolos y la comunicación entre un programa ejecutable y el sistema operativo Linux
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Generación de binario ejecutable nativo |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:

Estoy desarrollando el compilador Lenguajito
utilizando lenguaje C, GCC y Google Colab.

Actualmente estoy trabajando en la etapa de
enlace y generacion de archivos ejecutables ELF
para sistemas operativos Linux.

Necesito comprender como se interpreta el
codigo de salida de un programa y como se
identifican los simbolos sin resolver.

Rol:

Actua como ingeniero de software especializado
en compiladores, arquitectura x86-64,
sistemas operativos y enlazadores.

Especificacion:

Respeta las firmas establecidas en el archivo
api_sesion38.h:

int codigo_salida(int retorno_main);

int simbolos_sin_resolver(const char *tabla);

Para codigo_salida():

1. Recibir un valor entero correspondiente
   al retorno de la funcion main.

2. Conservar solamente los ocho bits menos
   significativos mediante una mascara 0xFF.

3. Convertir el valor a unsigned int antes
   de realizar la operacion de bits.

4. Retornar un resultado entre 0 y 255.

5. Aceptar valores positivos, negativos
   y mayores que 255.

Ejemplos:

codigo_salida(42)  = 42
codigo_salida(256) = 0
codigo_salida(-1)  = 255

Para simbolos_sin_resolver():

1. Recibir una cadena que representa una
   tabla de simbolos.

2. Identificar los tokens separados por
   espacios u otros caracteres de separacion.

3. Contabilizar solamente los tokens
   terminados exactamente en :U.

4. Ignorar los simbolos terminados en :T.

5. Utilizar una funcion auxiliar para
   identificar la terminacion :U.

6. Recorrer la cadena una sola vez.

7. Conservar los ultimos dos caracteres
   de cada token.

8. Validar que el puntero no sea NULL.

9. Retornar cero cuando la tabla este vacia.

10. Evitar desbordamientos del contador
    mediante INT_MAX.

11. No utilizar memoria dinamica.

12. No modificar la cadena original.

13. Utilizar isspace() con una conversion
    segura a unsigned char.

Ejemplo:

Entrada:

printf:U malloc:U main:T

Salida esperada:

2

Output:

Entrega solamente codigo modular en C
y su analisis de complejidad.

No incluyas la funcion main().
No modifiques las firmas oficiales.
No utilices bibliotecas externas.

El codigo debe compilar utilizando:

-std=c11 -Wall -Wextra -Werror

La funcion codigo_salida debe tener
complejidad temporal O(1).

La funcion simbolos_sin_resolver debe tener
complejidad temporal O(n) y espacial O(1).
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion38.h"
#include <ctype.h>
#include <limits.h>
#include <stddef.h>

/* Obtener el codigo de salida de 8 bits. */
int codigo_salida(int retorno_main) {

    return (int)((unsigned int)retorno_main & 0xFFu);
}

/* Identificar la terminacion de un simbolo indefinido. */
static int es_indefinido(char anterior, char ultimo) {

    return anterior == ':' && ultimo == 'U';
}

/* Contabilizar los simbolos sin resolver. */
int simbolos_sin_resolver(const char *tabla) {

    /* Validar el puntero recibido. */
    if (tabla == NULL)
        return 0;

    int contador = 0;

    char anterior = '\0';
    char ultimo = '\0';

    /* Recorrer la tabla de simbolos. */
    for (const char *p = tabla; ; p++) {

        /* Detectar el final de un token. */
        if (*p == '\0' ||
            isspace((unsigned char)*p)) {

            /* Verificar si termina en :U. */
            if (es_indefinido(anterior, ultimo)) {

                /* Evitar desbordamiento del contador. */
                if (contador == INT_MAX)
                    return INT_MAX;

                contador++;
            }

            /* Reiniciar los caracteres almacenados. */
            anterior = '\0';
            ultimo = '\0';

            /* Finalizar al terminar la cadena. */
            if (*p == '\0')
                break;

        } else {

            /* Conservar los ultimos dos caracteres. */
            anterior = ultimo;
            ultimo = *p;
        }
    }

    return contador;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Comprobación de código de salida ($?)

### Salida del harness
```text
=== AUDITORIA SESION 38 - Llamada a ensamblador as y enlazador gcc ===
Caso                               esperado:              obtenido:              resultado
[ 1] codigo_salida(42)                  esperado: 42           obtenido: 42           OK
[ 2] codigo_salida(256)                 esperado: 0            obtenido: 0            OK
[ 3] codigo_salida(-1)                  esperado: 255          obtenido: 255          OK
[ 4] simbolos_sin_resolver("printf:U malloc:U main:T") esperado: 2            obtenido: 2            OK
[ 5] simbolos_sin_resolver("")          esperado: 0            obtenido: 0            OK
[ 6] simbolos_sin_resolver("main:T")    esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion38.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
