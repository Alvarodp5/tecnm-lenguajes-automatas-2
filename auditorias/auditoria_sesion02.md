# Bitácora de Requerimientos y Auditoría IA — Sesión 02
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Gestión en GitHub Web y Nodos Dinámicos  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot  
**Matrícula:** 24531397 
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Lista enlazada de tokens en Heap  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue reservar memoria dinámica para cada nodo, mantener correctamente los enlaces entre los tokens y liberar la memoria sin perder las referencias de los nodos siguientes. También fue necesario validar los punteros NULL y evitar desbordamientos al copiar los lexemas.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Gestión de memoria dinámica C99/Rust |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando una lista enlazada
de tokens para un compilador en lenguaje C.

Rol:
Actúa como ingeniero de software especializado
en sistemas y compiladores.

Especificación:
Implementa las funciones agregar_token(),
contar_tokens() y liberar_lista(),
respetando las firmas del archivo
api_sesion02.h.

Utiliza la estructura NodoToken,
que contiene un arreglo lexema de
16 caracteres y un puntero siguiente.

Reserva memoria dinámica mediante malloc()
para cada nodo nuevo.

Agrega los tokens al final de la lista,
conservando el orden de inserción.

Valida los lexemas NULL y los errores
de asignación de memoria.

Copia un máximo de 15 caracteres y
garantiza la terminación con '\0'.

El último nodo debe apuntar a NULL.

La función contar_tokens() debe devolver
la cantidad de nodos existentes.

La función liberar_lista() debe liberar
todos los nodos mediante free().

Conserva la referencia al siguiente nodo
antes de liberar el nodo actual.

Evita accesos a memoria liberada,
desbordamientos y fugas de memoria.

Salida:
Entrega únicamente código modular en C
y su análisis de complejidad.
No incluyas la función main().
El código debe compilar con
-Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion02.h"
#include <stdlib.h>
#include <string.h>

/* Agregar un token al final de la lista. */
NodoToken *agregar_token(NodoToken *cabeza,
                        const char *lexema) {

    /* Validar el lexema recibido. */
    if (lexema == NULL) {
        return cabeza;
    }

    /* Reservar memoria para el nuevo nodo. */
    NodoToken *nuevo = malloc(sizeof(NodoToken));

    if (nuevo == NULL) {
        return cabeza;
    }

    /* Copiar el lexema de forma segura. */
    strncpy(nuevo->lexema, lexema,
            sizeof(nuevo->lexema) - 1);

    nuevo->lexema[sizeof(nuevo->lexema) - 1] = '\0';

    nuevo->siguiente = NULL;

    /* Verificar si la lista esta vacia. */
    if (cabeza == NULL) {
        return nuevo;
    }

    /* Buscar el ultimo nodo. */
    NodoToken *actual = cabeza;

    while (actual->siguiente != NULL) {

        actual = actual->siguiente;
    }

    /* Enlazar el nuevo token. */
    actual->siguiente = nuevo;

    return cabeza;
}

/* Contar los tokens de la lista. */
int contar_tokens(NodoToken *cabeza) {

    int contador = 0;

    while (cabeza != NULL) {

        contador++;

        cabeza = cabeza->siguiente;
    }

    return contador;
}

/* Liberar la memoria de todos los nodos. */
void liberar_lista(NodoToken *cabeza) {

    while (cabeza != NULL) {

        NodoToken *temporal = cabeza;

        cabeza = cabeza->siguiente;

        free(temporal);
    }
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Prevención de Use-After-Free y cadenas nulas

### Salida del harness
```text
=== AUDITORIA SESION 02 - Lista enlazada de tokens en heap ===
Caso                               esperado:              obtenido:              resultado
[ 1] agregar_token(NULL,"if")           esperado: if           obtenido: if           OK
[ 2] contar_tokens(3 tokens)            esperado: 3            obtenido: 3            OK
[ 3] orden: segundo token               esperado: dos          obtenido: dos          OK
[ 4] ultimo->siguiente == NULL          esperado: 1            obtenido: 1            OK
[ 5] contar_tokens(NULL)                esperado: 0            obtenido: 0            OK
[ 6] liberar_lista(NULL)                esperado: sin crash    obtenido: sin crash    OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion02.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
