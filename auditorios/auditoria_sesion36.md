# Bitácora de Requerimientos y Auditoría IA — Sesión 36
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Traducción de Comparaciones y Saltos  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot 
**Matrícula:** 24531397 
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Instrucciones cmp, jmp y saltos condicionales  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue comprender cómo se traducen los operadores relacionales de un lenguaje de alto nivel a instrucciones de salto condicional en ensamblador x86-64.

Fue necesario identificar que las comparaciones con signo y sin signo utilizan diferentes instrucciones, aunque representen el mismo operador relacional.

Por ejemplo, una comparación de menor que utiliza la instrucción jl cuando los números tienen signo, mientras que utiliza jb cuando los números se interpretan sin signo.

Otro problema importante fue comprender el funcionamiento de la instrucción cmp, debido a que esta modifica las banderas de estado del procesador sin almacenar directamente el resultado de la comparación.

Para resolver esta situación, en la implementación manual se utilizaron estructuras condicionales y la función strcmp(), permitiendo identificar cada operador y devolver la instrucción correspondiente.

También se incorporaron validaciones para detectar operadores desconocidos y punteros nulos, evitando posibles errores durante la ejecución.

Finalmente, se implementó la función evaluar_salto(), encargada de comprobar si una comparación entre dos números enteros con signo es verdadera o falsa.

Esta práctica permitió comprender cómo las estructuras de control if, else y while pueden traducirse a instrucciones que modifican el flujo de ejecución del procesador.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Mapeo de banderas de estado de CPU |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:

Estoy desarrollando el backend de un compilador
denominado Lenguajito utilizando lenguaje C,
GCC y Google Colab.

Necesito implementar un mecanismo que traduzca
operadores relacionales a instrucciones de salto
condicional en ensamblador x86-64.

Rol:

Actua como ingeniero de software especializado
en compiladores, lenguaje ensamblador,
control de flujo y arquitectura de procesadores.

Especificacion:

Respeta el contrato definido en api_sesion36.h.

Implementa las siguientes funciones:

const char *salto_para(const char *operador,
                       int con_signo);

int evaluar_salto(const char *operador,
                  long a, long b);

La funcion salto_para debe:

1. Reconocer los operadores relacionales:

   <, <=, >, >=, ==, !=.

2. Utilizar los siguientes saltos cuando
   la comparacion sea con signo:

   <  -> jl
   <= -> jle
   >  -> jg
   >= -> jge
   == -> je
   != -> jne

3. Utilizar los siguientes saltos cuando
   la comparacion sea sin signo:

   <  -> jb
   <= -> jbe
   >  -> ja
   >= -> jae
   == -> je
   != -> jne

4. Retornar "nop" cuando el operador sea
   desconocido o el puntero sea NULL.

5. Utilizar arreglos constantes para almacenar
   los operadores y sus instrucciones de salto.

6. Utilizar una funcion auxiliar para identificar
   el indice del operador correspondiente.

La funcion evaluar_salto debe:

1. Recibir un operador y dos valores de tipo long.

2. Realizar la comparacion correspondiente
   utilizando enteros con signo.

3. Retornar 1 cuando la condicion sea verdadera.

4. Retornar 0 cuando la condicion sea falsa.

5. Retornar 0 cuando el operador sea desconocido
   o el puntero sea NULL.

6. Utilizar una estructura switch para seleccionar
   la operacion correspondiente.

7. No utilizar memoria dinamica.

Ejemplos:

salto_para("<", 1)  -> "jl"
salto_para("<", 0)  -> "jb"
salto_para("==", 0) -> "je"

evaluar_salto("<", 3, 5)  -> 1
evaluar_salto(">=", 5, 5) -> 1
evaluar_salto("!=", 7, 7) -> 0

Output:

Entrega solamente codigo modular en lenguaje C
y su analisis de complejidad.

No incluyas la funcion main().
No modifiques las firmas oficiales.
Utiliza bibliotecas estandar.

El codigo debe compilar correctamente con:

-std=c11 -Wall -Wextra -Werror

La complejidad temporal y espacial auxiliar
debe ser O(1), considerando los seis operadores
establecidos por el contrato.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion36.h"
#include <string.h>

/* Identificar el operador relacional. */
static int identificar_operador(const char *operador) {

    static const char *const operadores[] = {
        "<", "<=", ">", ">=", "==", "!="
    };

    if (operador == NULL)
        return -1;

    for (int i = 0; i < 6; i++) {

        if (strcmp(operador, operadores[i]) == 0)
            return i;
    }

    return -1;
}

/* Seleccionar la instruccion de salto. */
const char *salto_para(const char *operador, int con_signo) {

    static const char *const saltos_signo[] = {
        "jl", "jle", "jg", "jge", "je", "jne"
    };

    static const char *const saltos_sin_signo[] = {
        "jb", "jbe", "ja", "jae", "je", "jne"
    };

    int indice = identificar_operador(operador);

    if (indice < 0)
        return "nop";

    return con_signo
           ? saltos_signo[indice]
           : saltos_sin_signo[indice];
}

/* Evaluar la condicion relacional. */
int evaluar_salto(const char *operador, long a, long b) {

    switch (identificar_operador(operador)) {

        case 0: return a < b;
        case 1: return a <= b;
        case 2: return a > b;
        case 3: return a >= b;
        case 4: return a == b;
        case 5: return a != b;

        default: return 0;
    }
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Estructuras if y ciclos en ensamblador

### Salida del harness
```text
=== AUDITORIA SESION 36 - Instrucciones cmp, jmp y saltos condicionales ===
Caso                               esperado:              obtenido:              resultado
[ 1] salto_para("<", 1)                 esperado: jl           obtenido: jl           OK
[ 2] salto_para("<", 0)                 esperado: jb           obtenido: jb           OK
[ 3] salto_para("==", 0)                esperado: je           obtenido: je           OK
[ 4] evaluar_salto("<", 3, 5)           esperado: 1            obtenido: 1            OK
[ 5] evaluar_salto(">=", 5, 5)          esperado: 1            obtenido: 1            OK
[ 6] evaluar_salto("!=", 7, 7)          esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion36.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
