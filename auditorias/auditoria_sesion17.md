# Bitácora de Requerimientos y Auditoría IA — Sesión 17
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Comprobación Semántica de Retornos  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot
**Matrícula:** 24531397  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Validación de tipo de sentencia return  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue implementar un mecanismo que permitiera verificar que el valor retornado por una función fuera compatible con el tipo de dato establecido en su declaración.

Fue necesario diferenciar las funciones que devuelven valores de aquellas declaradas como void, debido a que estas últimas no deben retornar una expresión con valor.

Otro problema importante fue comprobar que todas las rutas de ejecución de una función que requiere un valor de retorno se encuentren cubiertas. Por ejemplo, una estructura condicional if puede contener una sentencia return, pero dejar otra ruta sin un valor de retorno.

También fue necesario establecer una prioridad entre los errores semánticos. Cuando existe un tipo incompatible y una ruta sin retorno, primero debe reportarse el error de tipo.

Se incorporaron validaciones para detectar punteros NULL, cantidades negativas y conteos incoherentes de rutas de ejecución.

Esta práctica permitió comprender cómo un compilador verifica la compatibilidad de tipos y garantiza que las funciones cumplan con sus obligaciones de retorno mediante el análisis semántico.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Rutas de ejecución con retorno garantizado |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de análisis
semántico para un compilador en lenguaje C,
utilizando Google Colab y GCC.

El módulo debe verificar los tipos de retorno
de las funciones y comprobar que todas las
rutas de ejecución necesarias tengan una
sentencia return.

Rol:
Actúa como ingeniero de software especializado
en sistemas, compiladores, análisis semántico,
compatibilidad de tipos y flujo de control.

Especificación:
Implementa la siguiente función, respetando
el contrato api_sesion17.h:

int diagnosticar_retorno(
    const char *tipo_funcion,
    const char *tipo_expresion,
    int rutas_totales,
    int rutas_con_return
);

La implementación debe:

1. Validar que tipo_funcion no sea NULL.

2. Validar que tipo_expresion no sea NULL.

3. Rechazar cantidades de rutas totales
   menores o iguales a cero.

4. Rechazar cantidades negativas de rutas
   que contienen return.

5. Rechazar cantidades de rutas con retorno
   superiores a las rutas totales.

6. Identificar las funciones de tipo void.

7. Rechazar expresiones con valor cuando
   la función sea de tipo void.

8. Rechazar expresiones void cuando la
   función requiera devolver un valor.

9. Aceptar tipos de retorno iguales.

10. Permitir la conversión de int a double.

11. Rechazar la conversión de double a int
    según las reglas del laboratorio.

12. Comprobar que todas las rutas de una
    función no-void tengan retorno.

13. Priorizar los errores de incompatibilidad
    de tipos antes de los errores de rutas.

14. Utilizar strcmp() para comparar los tipos.

15. No utilizar memoria dinámica.

Utiliza los siguientes valores de retorno:

 0: Retorno correcto.
 1: Tipo de retorno incompatible.
 2: Existe una ruta sin retorno.
-1: Argumentos inválidos o conteos incoherentes.

Salida:
Entrega únicamente código modular en C
y su análisis de complejidad temporal
y espacial.

No incluyas la función main().

No utilices bibliotecas externas
no estándar.

Respeta la firma del contrato original
y permite la compilación mediante GCC
con -Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion17.h"
#include <string.h>

/* Diagnosticar los retornos de una funcion. */
int diagnosticar_retorno(
    const char *tipo_funcion,
    const char *tipo_expresion,
    int rutas_totales,
    int rutas_con_return
) {

    /* Validar los argumentos recibidos. */
    if (!tipo_funcion || !tipo_expresion ||
        rutas_totales <= 0 ||
        rutas_con_return < 0 ||
        rutas_con_return > rutas_totales) {

        return -1;
    }

    /* Identificar los tipos void. */
    int es_void =
        strcmp(tipo_funcion, "void") == 0;

    int expr_void =
        strcmp(tipo_expresion, "void") == 0;

    /* Validar funciones de tipo void. */
    if (es_void) {

        return expr_void ? 0 : 1;
    }

    /* Rechazar expresiones void incompatibles. */
    if (expr_void) {

        return 1;
    }

    /* Comprobar la compatibilidad de tipos. */
    int compatible =
        strcmp(tipo_funcion, tipo_expresion) == 0 ||
        (strcmp(tipo_funcion, "double") == 0 &&
         strcmp(tipo_expresion, "int") == 0);

    /* Priorizar los errores de tipo. */
    if (!compatible) {

        return 1;
    }

    /* Comprobar todas las rutas de retorno. */
    if (rutas_con_return < rutas_totales) {

        return 2;
    }

    /* Retorno semanticamente correcto. */
    return 0;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Funciones sin retorno o retornos mixtos

### Salida del harness
```text
=== AUDITORIA SESION 17 - Validacion de retornos y rutas ===
Caso                               esperado:              obtenido:              resultado
[ 1] int con int y dos rutas            esperado: 0            obtenido: 0            OK
[ 2] void devuelve valor                esperado: 1            obtenido: 1            OK
[ 3] ruta sin retorno                   esperado: 2            obtenido: 2            OK
[ 4] double acepta int                  esperado: 0            obtenido: 0            OK
[ 5] int no acepta double               esperado: 1            obtenido: 1            OK
[ 6] cero rutas de ejecucion            esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion17.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
