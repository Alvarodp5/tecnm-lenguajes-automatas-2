# Bitácora de Requerimientos y Auditoría IA — Sesión 16
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Firmas de Función y Parámetros  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot  
**Matrícula:** 24531397 
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Registro de prototipos y aridad  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue implementar un mecanismo que permitiera comprobar si una llamada a una función cumple con la cantidad de parámetros establecidos en su declaración original.

Fue necesario utilizar una estructura que almacenara el nombre de cada función y su aridad, es decir, la cantidad de parámetros que debe recibir.

Otro problema importante fue diferenciar una función inexistente de una función registrada que recibe una cantidad incorrecta de argumentos. Aunque ambas situaciones representan errores semánticos, deben generar resultados diferentes para facilitar su identificación dentro del compilador.

También fue necesario realizar comparaciones exactas mediante strcmp(), evitando confundir funciones con nombres similares.

Se incorporaron validaciones para detectar catálogos NULL, nombres inválidos y cantidades negativas de argumentos, evitando operaciones incorrectas durante la ejecución.

Esta práctica permitió comprender cómo un compilador verifica las llamadas a funciones durante el análisis semántico, garantizando que la cantidad de argumentos coincida con la firma previamente registrada.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Coincidencia estricta de parámetros |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de análisis
semántico para un compilador en lenguaje C,
utilizando Google Colab y GCC.

El módulo debe verificar que las llamadas
a funciones coincidan con las firmas
previamente registradas en un catálogo.

Rol:
Actúa como ingeniero de software especializado
en sistemas, compiladores, análisis semántico,
estructuras de datos y validación de funciones.

Especificación:
Implementa la siguiente función, respetando
el contrato api_sesion16.h:

int verificar_llamada(
    const Funcion *catalogo,
    int total,
    const char *nombre,
    int nargs
);

Utiliza la estructura Funcion definida
en el archivo de cabecera.

Cada función registrada contiene:

- Nombre de la función.
- Aridad o cantidad de parámetros formales.

La implementación debe:

1. Validar que el catálogo no sea NULL.

2. Validar que el nombre recibido no sea NULL.

3. Rechazar cantidades negativas de argumentos.

4. Rechazar cantidades negativas de funciones
   registradas en el catálogo.

5. Recorrer secuencialmente el catálogo.

6. Comparar los nombres mediante strcmp().

7. Evitar comparar registros cuyo nombre
   sea NULL.

8. Realizar una búsqueda exacta del nombre.

9. Comparar la aridad declarada con la
   cantidad de argumentos recibidos.

10. Aceptar funciones con cero parámetros
    únicamente cuando reciban cero argumentos.

11. No modificar el contenido del catálogo.

12. No utilizar memoria dinámica.

Utiliza los siguientes valores de retorno:

1: Función encontrada y aridad correcta.

0: Función encontrada, pero la cantidad
   de argumentos es incorrecta.

-1: Función inexistente o argumentos inválidos.

Considera que el catálogo contiene registros
válidos y que el parámetro total corresponde
a la cantidad real de elementos disponibles.

Salida:
Entrega únicamente código modular en C
y su análisis de complejidad temporal
y espacial.

No incluyas la función main().

No utilices bibliotecas externas
no estándar.

Respeta las firmas del contrato original
y permite la compilación mediante GCC
con -Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion16.h"
#include <string.h>

/* Verificar una llamada a una funcion. */
int verificar_llamada(
    const Funcion *catalogo,
    int total,
    const char *nombre,
    int nargs
) {

    /* Validar los argumentos recibidos. */
    if (catalogo == NULL ||
        nombre == NULL ||
        nargs < 0 ||
        total < 0) {

        return -1;
    }

    /* Recorrer el catalogo de funciones. */
    for (int i = 0; i < total; i++) {

        /* Comparar el nombre de la funcion. */
        if (catalogo[i].nombre != NULL &&
            strcmp(catalogo[i].nombre,
                   nombre) == 0) {

            /* Comprobar la cantidad de argumentos. */
            return (catalogo[i].aridad == nargs)
                   ? 1 : 0;
        }
    }

    /* Funcion no registrada. */
    return -1;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Llamadas con número incorrecto de args

### Salida del harness
```text
=== AUDITORIA SESION 16 - Registro de prototipos y aridad ===
Caso                               esperado:              obtenido:              resultado
[ 1] suma con 3 argumentos              esperado: 1            obtenido: 1            OK
[ 2] suma con 2 argumentos              esperado: 0            obtenido: 0            OK
[ 3] suma con 4 argumentos              esperado: 0            obtenido: 0            OK
[ 4] funcion no registrada              esperado: -1           obtenido: -1           OK
[ 5] main sin argumentos                esperado: 1            obtenido: 1            OK
[ 6] nombre NULL                        esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion16.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
