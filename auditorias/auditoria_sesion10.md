# Bitácora de Requerimientos y Auditoría IA — Sesión 10
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Hito 1: Mini-Evaluador de Expresiones  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot 
**Matrícula:** 24531397 
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Integración AST y Tipado Estático  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue integrar los conocimientos adquiridos durante las sesiones anteriores para desarrollar un mini-evaluador capaz de interpretar expresiones aritméticas directamente desde una cadena de caracteres.

Fue necesario implementar un analizador descendente recursivo que respetara la precedencia de los operadores, permitiendo que las multiplicaciones y divisiones se ejecutaran antes que las sumas y restas. También se incorporó el manejo de paréntesis para modificar el orden de evaluación de las operaciones.

Durante la compilación de la implementación manual se presentó un error relacionado con la declaración duplicada de la estructura Parser. El compilador detectó un conflicto de tipos que impedía ejecutar el harness.

Después de revisar la implementación, se obtuvo una compilación exitosa y las seis pruebas fueron superadas correctamente.

Otra dificultad fue distinguir entre los errores de sintaxis y las divisiones entre cero, utilizando códigos de error independientes. Esto permitió que el evaluador identificara expresiones incorrectas sin finalizar abruptamente la ejecución del programa.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Contrato formal de Frontend Semántico |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un mini-evaluador de
expresiones aritméticas como parte del
Hito 1 de un compilador en lenguaje C,
utilizando Google Colab y GCC.

Rol:
Actúa como ingeniero de software especializado
en sistemas, compiladores, análisis sintáctico
y análisis semántico.

Especificación:
Implementa la función evaluar_expresion(),
respetando la firma establecida en el
archivo api_sesion10.h:

long evaluar_expresion(const char *fuente,
                       int *error);

Utiliza una estructura Parser que almacene
un puntero a la expresión y un código de error.

Implementa las siguientes funciones:

saltar():
Ignora los espacios presentes en la expresión.

primaria():
Reconoce números enteros y expresiones
encerradas entre paréntesis.

termino():
Evalúa multiplicaciones y divisiones.

expr():
Evalúa sumas y restas respetando
la precedencia de operadores.

evaluar_expresion():
Inicializa el analizador, procesa la expresión
completa y devuelve el resultado obtenido.

Respeta las siguientes reglas:

1. La multiplicación y la división tienen
   mayor precedencia que la suma y la resta.

2. Los paréntesis modifican el orden
   de evaluación.

3. Permite números enteros y espacios.

4. No implementes variables ni menos unario.

5. Detecta divisiones entre cero.

6. Detecta expresiones incompletas,
   paréntesis incorrectos y caracteres
   no reconocidos.

Utiliza los siguientes códigos:

error = 0: Evaluación correcta.
error = 1: División entre cero.
error = 2: Error de sintaxis.

Cuando exista un error, devuelve 0
como resultado de la evaluación.

Valida los punteros NULL.

No utilices memoria dinámica ni bibliotecas
externas no estándar.

Salida:
Entrega únicamente código modular en C
y su análisis de complejidad.

No incluyas la función main().

Respeta las firmas del contrato original
y garantiza la compatibilidad con GCC
y las opciones -Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion10.h"
#include <ctype.h>
#include <stddef.h>

/* Estructura del analizador sintactico. */
typedef struct {
    const char *s;
    int error;
} Parser;

/* Ignorar espacios de la expresion. */
static void saltar(Parser *p) {
    while (*p->s == ' ') {
        p->s++;
    }
}

/* Declaracion anticipada. */
static long expr(Parser *p);

/* Reconocer numeros y parentesis. */
static long primaria(Parser *p) {

    saltar(p);

    /* Evaluar expresiones entre parentesis. */
    if (*p->s == '(') {

        p->s++;

        long v = expr(p);

        saltar(p);

        if (*p->s == ')') {
            p->s++;
        } else {
            p->error = 2;
        }

        return v;
    }

    /* Reconocer numeros enteros. */
    if (isdigit((unsigned char)*p->s)) {

        long v = 0;

        while (isdigit((unsigned char)*p->s)) {

            v = v * 10 + (*p->s - '0');

            p->s++;
        }

        return v;
    }

    /* Reportar error de sintaxis. */
    p->error = 2;

    return 0;
}

/* Evaluar multiplicaciones y divisiones. */
static long termino(Parser *p) {

    long v = primaria(p);

    while (p->error == 0) {

        saltar(p);

        char op = *p->s;

        if (op != '*' && op != '/') {
            break;
        }

        p->s++;

        long b = primaria(p);

        if (p->error != 0) {
            break;
        }

        if (op == '*') {

            v *= b;

        } else if (b == 0) {

            /* Division entre cero. */
            p->error = 1;

            return 0;

        } else {

            v /= b;
        }
    }

    return v;
}

/* Evaluar sumas y restas. */
static long expr(Parser *p) {

    long v = termino(p);

    while (p->error == 0) {

        saltar(p);

        char op = *p->s;

        if (op != '+' && op != '-') {
            break;
        }

        p->s++;

        long b = termino(p);

        if (p->error != 0) {
            break;
        }

        if (op == '+') {

            v += b;

        } else {

            v -= b;
        }
    }

    return v;
}

/* Funcion principal del mini-evaluador. */
long evaluar_expresion(const char *fuente,
                       int *error) {

    static int sin_error;

    /* Validar el puntero de error. */
    if (error == NULL) {
        error = &sin_error;
    }

    *error = 0;

    /* Validar la expresion recibida. */
    if (fuente == NULL) {

        *error = 2;

        return 0;
    }

    /* Inicializar el analizador. */
    Parser p = {fuente, 0};

    /* Evaluar la expresion completa. */
    long v = expr(&p);

    saltar(&p);

    /* Detectar caracteres sobrantes. */
    if (p.error == 0 && *p.s != '\0') {

        p.error = 2;
    }

    /* Comunicar el codigo de error. */
    *error = p.error;

    /* Devolver el resultado final. */
    return p.error != 0 ? 0 : v;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Batería de 10 expresiones mixtas complejas

### Salida del harness
```text
=== AUDITORIA SESION 10 - Mini-evaluador de expresiones (Hito 1) ===
Caso                               esperado:              obtenido:              resultado
[ 1] "2+3*4"                            esperado: 14           obtenido: 14           OK
[ 2] "(2+3)*4"                          esperado: 20           obtenido: 20           OK
[ 3] "10/0" -> error 1                  esperado: 1            obtenido: 1            OK
[ 4] "2+" -> error 2                    esperado: 2            obtenido: 2            OK
[ 5] "  7 "                             esperado: 7            obtenido: 7            OK
[ 6] "5-10"                             esperado: -5           obtenido: -5           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion10.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
