# Bitácora de Requerimientos y Auditoría IA — Sesión 31
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Introducción a Ensamblador x86-64  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot
**Matrícula:** 24531397 
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Mapeo de TAC a instrucciones mov/add/sub  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue comprender cómo las operaciones representadas mediante código de tres direcciones pueden relacionarse con las instrucciones que utiliza una CPU de arquitectura x86-64.

Fue necesario identificar los operadores aritméticos y relacionarlos con sus respectivos mnemónicos en sintaxis AT&T, como addq, subq e imulq.

Otro problema importante fue interpretar correctamente las cadenas de texto que representan instrucciones TAC. Para ello, fue necesario identificar el temporal, el signo de asignación, los operandos numéricos y el operador correspondiente.

También se consideraron los números negativos, los espacios adicionales, los operadores desconocidos y las instrucciones que presentan errores de sintaxis.

Respecto a la memoria, se utilizaron punteros para recorrer las cadenas sin necesidad de crear arreglos adicionales ni reservar memoria dinámica.

Finalmente, se utilizaron funciones incorporadas de GCC para realizar operaciones aritméticas sin provocar comportamiento indefinido por desbordamiento de enteros con signo.

Esta práctica permitió comprender la relación entre el código intermedio de un compilador y las instrucciones aritméticas de una arquitectura de procesamiento real.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Sintaxis estándar de ensamblador GNU |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando el backend de un compilador
denominado Lenguajito utilizando lenguaje C,
GCC y Google Colab.

Necesito relacionar las operaciones del codigo
de tres direcciones con las instrucciones
aritmeticas de la arquitectura x86-64.

Rol:
Actua como ingeniero de software especializado
en compiladores, arquitectura de computadoras,
lenguaje ensamblador GNU y seguridad de memoria.

Especificacion:
Respeta el contrato declarado en api_sesion31.h.

Implementa las siguientes funciones:

const char *mnemonico(char op);

long ejecutar_tac(const char *tac);

La funcion mnemonico debe:

1. Recibir un operador aritmetico.
2. Retornar addq para el operador +.
3. Retornar subq para el operador -.
4. Retornar imulq para el operador *.
5. Retornar nop para operadores desconocidos.

La funcion ejecutar_tac debe:

1. Recibir una instruccion TAC como cadena.
2. Reconocer el formato tN = A op B.
3. Identificar correctamente el temporal.
4. Validar el simbolo de asignacion.
5. Interpretar operandos enteros con signo.
6. Permitir espacios entre los elementos.
7. Realizar operaciones de suma, resta
   y multiplicacion.
8. Rechazar operadores desconocidos.
9. Retornar cero ante instrucciones invalidas.
10. Validar punteros nulos.
11. Detectar operandos fuera del rango de long.
12. Evitar comportamiento indefinido por
    desbordamiento aritmetico.
13. Rechazar caracteres sobrantes.
14. Utilizar funciones auxiliares modulares.
15. Evitar memoria dinamica innecesaria.

Ejemplos:

mnemonico('+') -> addq
mnemonico('-') -> subq
mnemonico('*') -> imulq
mnemonico('?') -> nop

ejecutar_tac("t0 = 4 + 5") -> 9
ejecutar_tac("t1 = 10 - 25") -> -15
ejecutar_tac("t2 = 7 * 6") -> 42

Output:
Entrega solamente codigo modular en lenguaje C
y su analisis de complejidad.

No incluyas la funcion main().
No modifiques las firmas del contrato.

Utiliza bibliotecas estandar y las funciones
incorporadas de GCC para controlar operaciones
aritmeticas.

El codigo debe compilar correctamente con:

-std=c11 -Wall -Wextra -Werror
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion31.h"
#include <ctype.h>
#include <stdlib.h>
#include <errno.h>
#include <stddef.h>

/* Relacionar operadores TAC con ensamblador. */
const char *mnemonico(char op) {

    switch (op) {

        case '+':
            return "addq";

        case '-':
            return "subq";

        case '*':
            return "imulq";

        default:
            return "nop";
    }
}

/* Ignorar espacios en la instruccion. */
static const char *omitir_espacios(const char *p) {

    while (isspace((unsigned char)*p))
        p++;

    return p;
}

/* Leer un numero entero con signo. */
static int leer_entero(const char **p, long *valor) {

    const char *inicio = omitir_espacios(*p);

    char *fin;

    errno = 0;

    long numero = strtol(inicio, &fin, 10);

    if (fin == inicio || errno == ERANGE)
        return 0;

    *valor = numero;
    *p = fin;

    return 1;
}

/* Identificar el temporal y la asignacion. */
static int leer_temporal(const char **p) {

    const char *s = omitir_espacios(*p);

    if (*s != 't')
        return 0;

    s++;

    if (!isdigit((unsigned char)*s))
        return 0;

    while (isdigit((unsigned char)*s))
        s++;

    s = omitir_espacios(s);

    if (*s != '=')
        return 0;

    *p = s + 1;

    return 1;
}

/* Realizar la operacion aritmetica. */
static long calcular(long a, char op, long b) {

    long resultado = 0;

    switch (op) {

        case '+':

            (void)__builtin_add_overflow(
                a, b, &resultado);

            break;

        case '-':

            (void)__builtin_sub_overflow(
                a, b, &resultado);

            break;

        case '*':

            (void)__builtin_mul_overflow(
                a, b, &resultado);

            break;

        default:
            return 0;
    }

    return resultado;
}

/* Interpretar y ejecutar una instruccion TAC. */
long ejecutar_tac(const char *tac) {

    if (!tac)
        return 0;

    const char *p = tac;

    long a = 0;
    long b = 0;

    if (!leer_temporal(&p))
        return 0;

    if (!leer_entero(&p, &a))
        return 0;

    p = omitir_espacios(p);

    char op = *p;

    if (op != '+' && op != '-' && op != '*')
        return 0;

    p++;

    if (!leer_entero(&p, &b))
        return 0;

    p = omitir_espacios(p);

    if (*p != '\0')
        return 0;

    return calcular(a, op, b);
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Ejecución de operaciones aritméticas en CPU

### Salida del harness
```text
=== AUDITORIA SESION 31 - Mapeo de TAC a instrucciones mov/add/sub ===
Caso                               esperado:              obtenido:              resultado
[ 1] mnemonico('+')                     esperado: addq         obtenido: addq         OK
[ 2] mnemonico('*')                     esperado: imulq        obtenido: imulq        OK
[ 3] mnemonico('?')                     esperado: nop          obtenido: nop          OK
[ 4] ejecutar_tac("t0 = 4 + 5")         esperado: 9            obtenido: 9            OK
[ 5] ejecutar_tac("t1 = 10 - 25")       esperado: -15          obtenido: -15          OK
[ 6] ejecutar_tac("t2 = 7 * 6")         esperado: 42           obtenido: 42           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion31.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
