# Bitácora de Requerimientos y Auditoría IA — Sesión 15
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Bloques Anidados y Ciclo de Vida  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot 
**Matrícula:** 24531397
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Operaciones Push y Pop de ámbito  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue comprender cómo administrar la creación y eliminación de ámbitos dentro de un compilador, especialmente cuando existen bloques anidados que contienen sus propias declaraciones.

Fue necesario implementar una estructura enlazada mediante punteros que permitiera conectar cada ámbito nuevo con su ámbito padre, conservando la jerarquía de los bloques.

Otro problema importante fue la administración de memoria dinámica mediante las funciones malloc() y free(). Cada vez que se abre un bloque, se debe reservar memoria para representar el nuevo ámbito. Cuando el bloque termina, esta memoria debe liberarse correctamente.

También fue necesario conservar el puntero hacia el ámbito padre antes de liberar el ámbito actual, debido a que acceder a una estructura después de ejecutar free() puede provocar errores de memoria.

Se incorporaron validaciones para evitar trabajar con punteros NULL, detectar errores de asignación de memoria y proteger el ámbito raíz, ya que este no necesariamente fue reservado mediante memoria dinámica.

Esta práctica permitió comprender cómo un compilador administra el ciclo de vida de los ámbitos y cómo recupera el contexto anterior cuando finaliza un bloque de código.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Liberación de memoria al cerrar bloque |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de administración
de ámbitos anidados para un compilador en
lenguaje C, utilizando Google Colab y GCC.

El módulo debe permitir crear nuevos ámbitos
al abrir bloques y eliminarlos correctamente
cuando finalice su ciclo de vida.

Rol:
Actúa como ingeniero de software especializado
en sistemas, compiladores, análisis semántico,
estructuras enlazadas y memoria dinámica.

Especificación:
Implementa las siguientes funciones,
respetando el contrato api_sesion15.h:

Ambito *push_ambito(Ambito *actual,
                    const char *nombre);

Ambito *pop_ambito(Ambito *actual);

Utiliza la estructura Ambito definida
en el archivo de cabecera.

La función push_ambito() debe:

1. Validar que el ámbito actual no sea NULL.

2. Validar que el nombre recibido no sea NULL.

3. Reservar memoria dinámica mediante malloc().

4. Comprobar que la reserva de memoria
   se haya realizado correctamente.

5. Almacenar el nombre del nuevo ámbito.

6. Enlazar el nuevo ámbito con el ámbito
   actual mediante el puntero padre.

7. Devolver el puntero al nuevo ámbito.

8. Devolver NULL cuando los argumentos sean
   inválidos o falle la reserva de memoria.

La función pop_ambito() debe:

1. Validar que el ámbito actual no sea NULL.

2. Identificar si el ámbito actual es la raíz.

3. Evitar liberar el ámbito raíz.

4. Guardar el puntero hacia el ámbito padre
   antes de liberar la memoria.

5. Liberar únicamente el ámbito actual
   mediante la función free().

6. Devolver el puntero hacia el ámbito padre.

7. Devolver NULL cuando se intente eliminar
   la raíz o se reciba un puntero NULL.

Considera que los ámbitos distintos de la
raíz fueron creados mediante push_ambito().

Los nombres almacenados deben permanecer
válidos durante la vida útil de cada ámbito.

Cada operación push debe corresponder
con una operación pop.

No utilices bibliotecas externas
no estándar.

Salida:
Entrega únicamente código modular en C
y su análisis de complejidad temporal
y espacial.

No incluyas la función main().

Respeta las firmas del contrato original
y permite la compilación mediante GCC
con -Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion15.h"
#include <stdlib.h>

/* Crear un nuevo ambito. */
Ambito *push_ambito(Ambito *actual,
                    const char *nombre) {

    /* Validar los argumentos recibidos. */
    if (actual == NULL || nombre == NULL) {
        return NULL;
    }

    /* Reservar memoria para el nuevo ambito. */
    Ambito *nuevo =
        (Ambito *)malloc(sizeof(Ambito));

    /* Comprobar la reserva de memoria. */
    if (nuevo == NULL) {
        return NULL;
    }

    /* Registrar el nombre del ambito. */
    nuevo->nombre = nombre;

    /* Enlazar con el ambito padre. */
    nuevo->padre = actual;

    /* Devolver el nuevo ambito. */
    return nuevo;
}

/* Eliminar el ambito actual. */
Ambito *pop_ambito(Ambito *actual) {

    /* Validar el puntero recibido. */
    if (actual == NULL) {
        return NULL;
    }

    /* Proteger el ambito raiz. */
    if (actual->padre == NULL) {
        return NULL;
    }

    /* Conservar la referencia al padre. */
    Ambito *padre = actual->padre;

    /* Liberar la memoria del ambito actual. */
    free(actual);

    /* Regresar al ambito anterior. */
    return padre;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Aislamiento de variables fuera de bloque

### Salida del harness
```text
=== AUDITORIA SESION 15 - Push y pop de ambitos ===
Caso                               esperado:              obtenido:              resultado
[ 1] nombre del ambito nuevo            esperado: if           obtenido: if           OK
[ 2] profundidad con dos push           esperado: 3            obtenido: 3            OK
[ 3] pop devuelve el padre              esperado: 1            obtenido: 1            OK
[ 4] pop sobre la raiz                  esperado: 1            obtenido: 1            OK
[ 5] push con padre NULL                esperado: 1            obtenido: 1            OK
[ 6] profundidad tras pop               esperado: 2            obtenido: 2            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion15.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
