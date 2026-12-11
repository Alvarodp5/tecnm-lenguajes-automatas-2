# Bitácora de Requerimientos y Auditoría IA — Sesión 33
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Derramamiento a Memoria (Spilling)  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot
**Matrícula:** 24531397
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Manejo de pila ante agotamiento de registros  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue comprender cómo administrar los valores temporales cuando la cantidad de registros disponibles en la CPU resulta insuficiente.

Debido a que los registros físicos son recursos limitados, fue necesario implementar un mecanismo que permita calcular cuántos valores deben trasladarse temporalmente a la memoria de pila.

Otro problema importante fue determinar qué valor debe desalojarse de un registro. Para solucionar esta situación, se utilizó una estrategia basada en el próximo uso más lejano, seleccionando aquel valor que tardará más tiempo en volver a utilizarse.

También fue necesario considerar situaciones en las que dos o más valores presentan la misma distancia de próximo uso. En estos casos, se conserva como víctima el elemento que tiene el índice menor.

Respecto a la seguridad de memoria, se implementaron validaciones para evitar acceder a arreglos vacíos, punteros nulos y cantidades negativas de elementos.

Esta práctica permitió comprender que el derramamiento a memoria, conocido como Register Spilling, es una técnica utilizada por los compiladores para continuar generando código cuando la cantidad de valores activos supera los registros disponibles.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Instrucciones push/pop hacia stack frame |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando el backend de un compilador
denominado Lenguajito utilizando lenguaje C,
GCC y Google Colab.

Necesito implementar un mecanismo de
derramamiento a memoria cuando la cantidad
de valores vivos supera la cantidad de
registros disponibles.

Rol:
Actua como ingeniero de software especializado
en compiladores, arquitectura x86-64,
administracion de registros y memoria de pila.

Especificacion:
Respeta el contrato declarado en api_sesion33.h.

Implementa las siguientes funciones:

int ranuras_derrame(int vivas, int registros);

int victima_desalojo(const int *proximos, int n);

La funcion ranuras_derrame debe:

1. Recibir la cantidad de valores vivos.
2. Recibir la cantidad de registros disponibles.
3. Calcular la diferencia entre ambas cantidades.
4. Retornar cero cuando los registros sean
   suficientes.
5. Rechazar cantidades negativas retornando cero.
6. Evitar operaciones aritmeticas invalidas.

La funcion victima_desalojo debe:

1. Recibir un arreglo de proximos usos.
2. Recibir la cantidad de elementos del arreglo.
3. Identificar el valor con el proximo uso
   mas lejano.
4. Retornar el indice del elemento seleccionado.
5. En caso de empate, conservar el indice menor.
6. Retornar -1 cuando el arreglo sea NULL.
7. Retornar -1 cuando la cantidad de elementos
   sea menor o igual a cero.
8. Evitar accesos fuera de los limites.
9. No modificar el arreglo original.
10. No utilizar memoria dinamica.
11. Utilizar una funcion auxiliar modular.

Ejemplos:

ranuras_derrame(12, 8) -> 4
ranuras_derrame(10, 8) -> 2
ranuras_derrame(3, 8)  -> 0

victima_desalojo({1,9,4}, 3) -> 1
victima_desalojo({2,2,2}, 3) -> 0
victima_desalojo(NULL, 0)    -> -1

Output:
Entrega solamente codigo modular en lenguaje C
y su analisis de complejidad.

No incluyas la funcion main().
No modifiques las firmas del contrato.
Utiliza bibliotecas estandar.

El codigo debe compilar correctamente con:

-std=c11 -Wall -Wextra -Werror
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion33.h"
#include <stddef.h>

/* Calcular las ranuras necesarias de derrame. */
int ranuras_derrame(int vivas, int registros) {

    if (vivas < 0 || registros < 0)
        return 0;

    return (vivas > registros)
           ? vivas - registros
           : 0;
}

/* Buscar el indice del proximo uso mas lejano. */
static int buscar_mayor(const int *valores, int n) {

    int indice = 0;

    for (int i = 1; i < n; i++) {

        if (valores[i] > valores[indice]) {

            indice = i;
        }
    }

    return indice;
}

/* Seleccionar el valor que debe desalojarse. */
int victima_desalojo(const int *proximos, int n) {

    if (proximos == NULL || n <= 0)
        return -1;

    return buscar_mayor(proximos, n);
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Estrés con más de 10 variables activas

### Salida del harness
```text
=== AUDITORIA SESION 33 - Manejo de pila ante agotamiento de registros ===
Caso                               esperado:              obtenido:              resultado
[ 1] ranuras_derrame(12, 8)             esperado: 4            obtenido: 4            OK
[ 2] ranuras_derrame(10, 8)             esperado: 2            obtenido: 2            OK
[ 3] ranuras_derrame(3, 8)              esperado: 0            obtenido: 0            OK
[ 4] victima_desalojo({1,9,4}, 3)       esperado: 1            obtenido: 1            OK
[ 5] victima_desalojo({2,2,2}, 3)       esperado: 0            obtenido: 0            OK
[ 6] victima_desalojo(NULL, 0)          esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion33.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
