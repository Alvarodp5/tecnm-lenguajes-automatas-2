# Bitácora de Requerimientos y Auditoría IA — Sesión 40
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Hito 4: Demostración Final del Compilador  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot
**Matrícula:** 24531397  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Compilador Modular Funcional Completo  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
Durante el desarrollo manual de esta última sesión, la principal dificultad fue integrar el reconocimiento de instrucciones, el almacenamiento de variables y la evaluación de expresiones matemáticas dentro de una misma función.

Fue necesario implementar un mecanismo que permitiera recorrer el código fuente, identificar los nombres de las variables, reconocer los operadores aritméticos y distinguir una asignación de una sentencia return.

Otro problema identificado fue la administración de la tabla de variables. Debido a que la implementación utiliza un arreglo de 16 elementos, fue necesario controlar su capacidad para evitar accesos fuera de los límites establecidos.

También identifiqué la importancia de respetar el orden de ejecución de las instrucciones, debido a que una variable puede depender del resultado de una asignación anterior.

Para resolver estas dificultades, dividí el procesamiento en funciones encargadas de reconocer identificadores, buscar variables, evaluar expresiones y almacenar resultados.

Finalmente, comprendí cómo los conocimientos adquiridos durante las sesiones anteriores pueden integrarse en un mismo flujo de procesamiento, desde la lectura del código fuente hasta la obtención de un resultado.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Reporte Final de Arquitectura y Pruebas |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:

Estoy desarrollando el compilador Lenguajito
como proyecto integrador de la materia
Lenguajes y Automatas II.

Actualmente estoy trabajando en la sesion 40,
correspondiente al Hito 4: Demostracion Final
del Compilador End-to-End.

El entorno de desarrollo utiliza lenguaje C,
GCC y Google Colab.

Rol:

Actua como ingeniero de software especializado
en compiladores, interpretes, analisis
sintactico, administracion de memoria
y optimizacion de algoritmos.

Especificacion:

Implementa la siguiente funcion respetando
el contrato oficial de api_sesion40.h:

long ejecutar_programa(const char *fuente);

Utiliza la estructura oficial:

typedef struct {
    char nombre[16];
    long valor;
} Variable;

Requerimientos funcionales:

1. Recibir un programa mediante una cadena
   de caracteres.

2. Reconocer instrucciones de asignacion.

3. Almacenar los valores de las variables
   dentro de una tabla de simbolos.

4. Permitir un maximo de 16 variables.

5. Actualizar el valor de una variable
   cuando se realice una nueva asignacion.

6. Reconocer numeros enteros e identificadores.

7. Permitir los operadores aritmeticos:

   + Suma.
   - Resta.
   * Multiplicacion.

8. Admitir como maximo un operador binario
   por expresion.

9. Reconocer la instruccion return.

10. Finalizar la ejecucion cuando se encuentre
    una instruccion return valida.

11. Retornar cero cuando una variable
    no haya sido asignada.

12. Retornar cero cuando el programa este
    vacio, sea NULL o no contenga return.

13. Validar los limites de los identificadores.

14. Detectar expresiones invalidas.

15. Evitar desbordamientos aritmeticos
    utilizando las funciones de GCC:

    __builtin_add_overflow
    __builtin_sub_overflow
    __builtin_mul_overflow

16. No utilizar memoria dinamica.

17. No modificar la cadena original.

18. Separar el procesamiento en funciones
    auxiliares para facilitar su mantenimiento.

Casos de prueba:

x = 5; return x + 3
Resultado: 8

x = 2; y = x * 3; return y - 1
Resultado: 5

a = 4; b = a * a; return b
Resultado: 16

return 7
Resultado: 7

x = 0; return x
Resultado: 0

return z
Resultado: 0

Output:

Entrega solamente codigo modular en C
y su analisis de complejidad.

No incluyas la funcion main().
No modifiques las firmas oficiales.
No utilices bibliotecas externas.

El codigo debe compilar con:

-std=c11 -Wall -Wextra -Werror

La complejidad temporal debe ser O(n),
considerando una tabla fija de 16 variables.

La complejidad espacial auxiliar debe
ser O(1).
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion40.h"
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <stddef.h>

/* Ignorar espacios en blanco. */
static const char *espacios(const char *p) {
    while (isspace((unsigned char)*p))
        p++;

    return p;
}

/* Validar el inicio de un identificador. */
static int inicio_nombre(char c) {
    return isalpha((unsigned char)c) || c == '_';
}

/* Validar los caracteres de un identificador. */
static int parte_nombre(char c) {
    return isalnum((unsigned char)c) || c == '_';
}

/* Buscar una variable en la tabla de simbolos. */
static int posicion(const Variable *vars,
                    int n, const char *nombre) {

    for (int i = 0; i < n; i++) {

        if (strcmp(vars[i].nombre, nombre) == 0)
            return i;
    }

    return -1;
}

/* Leer y validar un identificador. */
static int leer_identificador(const char **cursor,
                              char nombre[16]) {

    const char *p = espacios(*cursor);

    if (!inicio_nombre(*p))
        return 0;

    int i = 0;

    while (parte_nombre(*p)) {

        if (i >= 15)
            return 0;

        nombre[i++] = *p++;
    }

    nombre[i] = '\0';
    *cursor = p;

    return 1;
}

/* Obtener el valor de un numero o variable. */
static int leer_valor(const char **cursor,
                      const Variable *vars,
                      int n, long *valor) {

    const char *p = espacios(*cursor);

    int negativo = 0;

    if (*p == '+' || *p == '-') {

        negativo = (*p == '-');
        p = espacios(p + 1);
    }

    long v = 0;

    if (isdigit((unsigned char)*p)) {

        char *fin;

        errno = 0;

        v = strtol(p, &fin, 10);

        if (errno == ERANGE)
            return 0;

        p = fin;

    } else {

        char nombre[16];

        if (!leer_identificador(&p, nombre))
            return 0;

        int indice = posicion(vars, n, nombre);

        if (indice >= 0)
            v = vars[indice].valor;
    }

    /* Aplicar signo negativo de forma segura. */
    if (negativo) {

        if (__builtin_sub_overflow(0L, v, &v))
            return 0;
    }

    *valor = v;
    *cursor = p;

    return 1;
}

/* Evaluar una expresion aritmetica. */
static int expresion(const char **cursor,
                     const Variable *vars,
                     int n, long *resultado) {

    long a;
    long b;

    if (!leer_valor(cursor, vars, n, &a))
        return 0;

    const char *p = espacios(*cursor);

    if (*p == '+' || *p == '-' || *p == '*') {

        char op = *p++;

        if (!leer_valor(&p, vars, n, &b))
            return 0;

        int error;

        switch (op) {

            case '+':

                error =
                    __builtin_add_overflow(a, b, &a);

                break;

            case '-':

                error =
                    __builtin_sub_overflow(a, b, &a);

                break;

            default:

                error =
                    __builtin_mul_overflow(a, b, &a);

                break;
        }

        if (error)
            return 0;
    }

    p = espacios(p);

    /* Verificar el final de la expresion. */
    if (*p != ';' && *p != '\0')
        return 0;

    *resultado = a;
    *cursor = p;

    return 1;
}

/* Registrar o actualizar una variable. */
static int guardar(Variable *vars, int *n,
                   const char *nombre, long valor) {

    int indice = posicion(vars, *n, nombre);

    if (indice < 0) {

        /* Evitar superar la capacidad del arreglo. */
        if (*n >= 16)
            return 0;

        indice = (*n)++;

        strcpy(vars[indice].nombre, nombre);
    }

    vars[indice].valor = valor;

    return 1;
}

/* Ejecutar el programa completo. */
long ejecutar_programa(const char *fuente) {

    /* Validar la entrada. */
    if (fuente == NULL)
        return 0;

    /* Inicializar la tabla de variables. */
    Variable vars[16] = {0};

    int n = 0;

    const char *p = fuente;

    /* Recorrer las instrucciones del programa. */
    while (*(p = espacios(p)) != '\0') {

        if (*p == ';') {

            p++;
            continue;
        }

        char nombre[16];

        if (!leer_identificador(&p, nombre))
            return 0;

        p = espacios(p);

        long valor;

        /* Reconocer la sentencia return. */
        if (strcmp(nombre, "return") == 0) {

            if (!expresion(&p, vars, n, &valor))
                return 0;

            return valor;
        }

        /* Validar una asignacion. */
        if (*p != '=')
            return 0;

        p++;

        /* Evaluar la expresion asignada. */
        if (!expresion(&p, vars, n, &valor))
            return 0;

        /* Guardar el resultado. */
        if (!guardar(vars, &n, nombre, valor))
            return 0;

        if (*p == ';')
            p++;
    }

    /* Programa sin return. */
    return 0;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Batería de 10 programas completos de prueba

### Salida del harness
```text
=== AUDITORIA SESION 40 - Compilador Modular Funcional Completo ===
Caso                               esperado:              obtenido:              resultado
[ 1] x = 5; return x + 3                esperado: 8            obtenido: 8            OK
[ 2] x = 2; y = x * 3; return y - 1     esperado: 5            obtenido: 5            OK
[ 3] a = 4; b = a * a; return b         esperado: 16           obtenido: 16           OK
[ 4] return 7                           esperado: 7            obtenido: 7            OK
[ 5] x = 0; return x                    esperado: 0            obtenido: 0            OK
[ 6] return z                           esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion40.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
