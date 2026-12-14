# Bitácora de Requerimientos y Auditoría IA — Sesión 09
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Reporte Formal de Errores Semánticos  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot
**Matrícula:** 24531397
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Diagnóstico con línea y columna  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue construir un mensaje de diagnóstico que respetara exactamente el formato utilizado por GCC, incluyendo el nombre del archivo, el número de línea, la columna y la descripción del error semántico.

También fue necesario controlar la capacidad del buffer de salida, debido a que los mensajes de error pueden tener diferentes longitudes. Una escritura sin restricciones podría provocar un desbordamiento de memoria y afectar el funcionamiento del compilador.

Para resolver este problema se utilizó la función snprintf(), que permite construir cadenas de texto estableciendo un límite máximo de escritura. Además, se incorporaron condiciones para validar que el puntero de salida no fuera NULL y que la capacidad del buffer fuera mayor que cero.

Esta práctica permite comprender la importancia de proporcionar diagnósticos precisos que ayuden al programador a localizar y corregir errores dentro del código fuente.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Estructura estándar de errores GCC |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de diagnóstico
de errores semánticos para un compilador
en lenguaje C, utilizando Google Colab y GCC.

Rol:
Actúa como ingeniero de software especializado
en sistemas, compiladores y generación
de mensajes de diagnóstico.

Especificación:
Implementa la función reportar(),
respetando la firma establecida
en el archivo api_sesion09.h.

La función debe recibir los siguientes
parámetros:

const char *archivo
int linea
int columna
const char *mensaje
char *salida
int cap

Genera los mensajes de error utilizando
el siguiente formato estándar de GCC:

archivo:linea:columna: error: mensaje

Respeta exactamente los espacios,
los separadores y el orden establecido.

No agregues puntos finales ni saltos
de línea adicionales.

Utiliza snprintf() para construir
el mensaje dentro del buffer de salida.

Valida que el puntero salida no sea NULL
y que la capacidad sea mayor que cero.

Nunca escribas más de cap-1 caracteres.

Garantiza la terminación de la cadena
con el carácter '\0' cuando la capacidad
sea mayor que cero y el buffer sea válido.

Si el mensaje supera la capacidad disponible,
debe truncarse de manera segura.

Permite valores de línea y columna iguales
a cero, según el contrato de la sesión.

No utilices memoria dinámica ni variables
globales modificables.

La función no debe finalizar la ejecución
del programa después de generar un diagnóstico.

Salida:
Entrega únicamente código modular en C
y su análisis de complejidad.

No incluyas la función main().

Respeta las firmas del contrato original
y permite la compilación mediante GCC
con -Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion09.h"
#include <stdio.h>

/* Generar un diagnostico con formato GCC. */
void reportar(const char *archivo,
              int linea,
              int columna,
              const char *mensaje,
              char *salida,
              int cap) {

    /* Validar el buffer y su capacidad. */
    if (salida == NULL || cap <= 0) {
        return;
    }

    /* Construir el mensaje de error. */
    snprintf(salida, (size_t)cap,
             "%s:%d:%d: error: %s",
             archivo, linea, columna, mensaje);
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Múltiples errores sin abortar parser

### Salida del harness
```text
=== AUDITORIA SESION 09 - Diagnostico con linea y columna ===
Caso                               esperado:              obtenido:              resultado
[ 1] main.c:14:5
     esperado: main.c:14:5: error: tipo incompatible
     obtenido: main.c:14:5: error: tipo incompatible
     -> OK
[ 2] a.c:1:1
     esperado: a.c:1:1: error: x
     obtenido: a.c:1:1: error: x
     -> OK
[ 3] linea 0
     esperado: x.c:0:0: error: y
     obtenido: x.c:0:0: error: y
     -> OK
[ 4] cap=10 trunca                      esperado: main.c:14    obtenido: main.c:14    OK

RESULTADO: 4/4 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion09.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
