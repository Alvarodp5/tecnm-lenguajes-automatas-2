# Bitácora de Requerimientos y Auditoría IA — Sesión 07
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Evaluación de Expresiones Aritméticas  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot 
**Matrícula:** 24531397  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Evaluador recursivo de operaciones  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
Durante el desarrollo manual de esta sesión, la principal dificultad fue implementar una función recursiva capaz de recorrer un árbol sintáctico abstracto (AST) y evaluar correctamente las operaciones aritméticas almacenadas en sus nodos.

Uno de los problemas más importantes fue controlar la división entre cero, debido a que realizar esta operación sin una validación previa puede provocar un comportamiento indefinido y la interrupción del programa.

También fue necesario verificar que los nodos recibidos no fueran nulos y que pertenecieran a un tipo válido antes de acceder a sus propiedades.

Otra dificultad fue la propagación de errores durante las llamadas recursivas. Cuando un nodo hijo presenta un error, los nodos superiores deben detener su evaluación para evitar resultados incorrectos.

Para resolver estos problemas, utilicé condiciones de validación, códigos de error y comprobaciones de los límites numéricos establecidos por INT_MIN e INT_MAX.

Con esta práctica comprendí la importancia de detectar errores aritméticos durante el proceso de compilación, antes de que las instrucciones lleguen a ejecutarse.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Manejo estricto de división entre cero |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:

Estoy desarrollando un compilador como proyecto
integrador de Lenguajes y Automatas II.

Actualmente estoy trabajando en la sesion 07,
Evaluacion de Expresiones Aritmeticas
y Casos Limite.

Utilizo lenguaje C, GCC y Google Colab.

Rol:

Actua como ingeniero de software especializado
en compiladores, estructuras de datos,
arboles sintacticos abstractos, recursion
y seguridad de memoria.

Especificacion:

Implementa la siguiente funcion respetando
el contrato oficial de api_sesion07.h:

int evaluar(ASTNode *n, int *error);

Requerimientos funcionales:

1. Evaluar recursivamente un arbol AST.

2. Reconocer los nodos NODO_NUM y NODO_BINOP.

3. Cuando el nodo sea numerico, devolver
   directamente su valor.

4. Cuando el nodo sea una operacion binaria,
   evaluar primero sus hijos.

5. Admitir las siguientes operaciones:

   + Suma.
   - Resta.
   * Multiplicacion.
   / Division.
   % Modulo.

6. Comprobar que el divisor sea diferente
   de cero antes de realizar una division
   o una operacion de modulo.

7. Utilizar los siguientes codigos:

   error = 0: Operacion correcta.
   error = 1: Division o modulo entre cero.
   error = 2: Nodo u operacion invalida,
              o desbordamiento numerico.

8. Validar los punteros NULL.

9. Propagar los errores de los nodos hijos
   hacia los nodos superiores.

10. Detener la evaluacion cuando exista
    un error previo.

11. Detectar desbordamientos utilizando:

    __builtin_add_overflow
    __builtin_sub_overflow
    __builtin_mul_overflow

12. Validar el caso INT_MIN dividido entre -1.

13. No utilizar memoria dinamica.

14. No modificar la estructura AST original.

15. Separar la evaluacion recursiva de las
    operaciones aritmeticas.

Casos de prueba:

(2+3)*4           Resultado: 20
7/0               Error: 1
7%0               Error: 1
Arbol NULL        Error: 2
10-2-3            Resultado: 5
(8/2)+1           Resultado: 5

Output:

Entrega solamente codigo modular en C
y su analisis de complejidad.

No incluyas la funcion main().
No modifiques las firmas oficiales.
No utilices bibliotecas externas.

El codigo debe compilar utilizando:

-std=c11 -Wall -Wextra -Werror

La complejidad temporal debe ser O(n)
y la complejidad espacial auxiliar O(h),
donde n representa la cantidad de nodos
y h la altura del arbol.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion07.h"
#include <limits.h>
#include <stddef.h>

/* Ejecutar operaciones aritmeticas de forma segura. */
static int operar(char op, int a, int b, int *error) {

    int resultado = 0;

    switch (op) {

        case '+':

            if (__builtin_add_overflow(a, b, &resultado))
                *error = 2;

            break;

        case '-':

            if (__builtin_sub_overflow(a, b, &resultado))
                *error = 2;

            break;

        case '*':

            if (__builtin_mul_overflow(a, b, &resultado))
                *error = 2;

            break;

        case '/':
        case '%':

            /* Evitar division o modulo entre cero. */
            if (b == 0) {

                *error = 1;
                return 0;
            }

            /* Evitar desbordamiento aritmetico. */
            if (a == INT_MIN && b == -1) {

                *error = 2;
                return 0;
            }

            resultado = (op == '/') ? a / b : a % b;

            break;

        default:

            /* Operador no reconocido. */
            *error = 2;
            return 0;
    }

    return (*error == 0) ? resultado : 0;
}

/* Evaluar recursivamente los nodos del AST. */
static int evaluar_nodo(ASTNode *n, int *error) {

    /* Detener la evaluacion si existe un error. */
    if (*error != 0)
        return 0;

    /* Validar el nodo recibido. */
    if (n == NULL) {

        *error = 2;
        return 0;
    }

    switch (n->tipo) {

        case NODO_NUM:

            return n->valor;

        case NODO_BINOP: {

            /* Evaluar el hijo izquierdo. */
            int izquierda = evaluar_nodo(n->izq, error);

            if (*error != 0)
                return 0;

            /* Evaluar el hijo derecho. */
            int derecha = evaluar_nodo(n->der, error);

            if (*error != 0)
                return 0;

            /* Ejecutar la operacion correspondiente. */
            return operar(n->op, izquierda, derecha, error);
        }

        default:

            *error = 2;
            return 0;
    }
}

/* Funcion principal del contrato oficial. */
int evaluar(ASTNode *n, int *error) {

    if (error == NULL)
        return 0;

    return evaluar_nodo(n, error);
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Expresiones complejas y división por 0

### Salida del harness
```text
=== AUDITORIA SESION 07 - Evaluador recursivo con deteccion de errores ===
Caso                               esperado:              obtenido:              resultado
[ 1] (2+3)*4                            esperado: 20           obtenido: 20           OK
[ 2] 7/0 -> error 1                     esperado: 1            obtenido: 1            OK
[ 3] 7%0 -> error 1                     esperado: 1            obtenido: 1            OK
[ 4] arbol NULL -> error 2              esperado: 2            obtenido: 2            OK
[ 5] 10-2-3                             esperado: 5            obtenido: 5            OK
[ 6] (8/2)+1                            esperado: 5            obtenido: 5            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion07.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
