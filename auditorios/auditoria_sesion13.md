# Bitácora de Requerimientos y Auditoría IA — Sesión 13
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Manejo de Ámbitos (Scope Global/Local)  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot
**Matrícula:** 24531397
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Pila de tablas de símbolos (Stack Scopes)  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue comprender cómo administrar diferentes ámbitos dentro de un compilador, permitiendo que una variable pueda declararse en un ámbito global o local sin generar conflictos con otras variables del mismo nombre.

Fue necesario implementar una estructura que permitiera almacenar identificadores y mantener una conexión con el ámbito padre mediante punteros. Esta conexión permite realizar búsquedas jerárquicas desde el bloque actual hasta el ámbito global.

Otro problema importante fue implementar correctamente el ocultamiento de variables, conocido como shadowing. Cuando una variable se declara dentro de un ámbito local y existe otra con el mismo nombre en un ámbito superior, el compilador debe dar prioridad a la declaración más cercana.

También fue necesario controlar la capacidad máxima de cada ámbito, debido a que la estructura permite almacenar únicamente ocho identificadores. Se incorporaron validaciones para evitar declaraciones duplicadas, nombres vacíos y punteros NULL.

Esta práctica permitió comprender cómo un compilador determina la visibilidad de las variables y administra sus declaraciones dentro de diferentes bloques de código, sin necesidad de utilizar memoria dinámica.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Ocultamiento de variables (Shadowing) |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de manejo
de ámbitos para un compilador en lenguaje C,
utilizando Google Colab y GCC.

El módulo debe permitir declarar variables
en diferentes bloques y realizar búsquedas
jerárquicas de identificadores.

Rol:
Actúa como ingeniero de software especializado
en sistemas, compiladores, análisis semántico,
tablas de símbolos y estructuras enlazadas.

Especificación:
Implementa las siguientes funciones,
respetando el contrato api_sesion13.h:

int declarar(Ambito *ambito,
             const char *nombre);

const char *buscar(const Ambito *ambito,
                   const char *nombre);

Utiliza la estructura Ambito definida
en el archivo de cabecera.

Cada ámbito tiene una capacidad máxima
de ocho identificadores, establecida
mediante AMBITO_MAX.

La función declarar() debe:

1. Validar que el ámbito no sea NULL.

2. Rechazar nombres NULL o vacíos.

3. Buscar identificadores duplicados
   únicamente dentro del ámbito actual.

4. Permitir que un identificador exista
   en diferentes ámbitos.

5. Verificar que exista espacio disponible
   antes de insertar un nuevo nombre.

6. Almacenar el identificador dentro
   del arreglo nombres.

7. Incrementar el contador total después
   de realizar una inserción exitosa.

Utiliza los siguientes valores de retorno:

1: Declaración realizada correctamente.
0: Identificador duplicado en el ámbito.
-1: Argumento inválido o ámbito lleno.

La función buscar() debe:

1. Validar el nombre recibido.

2. Iniciar la búsqueda desde el ámbito
   actual.

3. Comparar los identificadores mediante
   strcmp().

4. Devolver el nombre del ámbito donde
   se encuentra el identificador.

5. Continuar hacia el ámbito padre cuando
   el identificador no exista localmente.

6. Respetar el ocultamiento de variables
   o shadowing.

7. Devolver NULL cuando el identificador
   no exista en ningún ámbito.

8. No modificar los registros durante
   la búsqueda.

No utilices memoria dinámica ni bibliotecas
externas no estándar.

Considera que los ámbitos se reciben
correctamente inicializados y enlazados.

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
#include "api_sesion13.h"
#include <string.h>
#include <stddef.h>

/* Declarar un identificador en el ambito actual. */
int declarar(Ambito *ambito,
             const char *nombre) {

    int i;

    /* Validar los argumentos recibidos. */
    if (ambito == NULL ||
        nombre == NULL ||
        nombre[0] == '\0') {

        return -1;
    }

    /* Buscar identificadores duplicados. */
    for (i = 0; i < ambito->total; i++) {

        if (ambito->nombres[i] != NULL &&
            strcmp(ambito->nombres[i],
                   nombre) == 0) {

            return 0;
        }
    }

    /* Verificar la capacidad del ambito. */
    if (ambito->total >= AMBITO_MAX) {

        return -1;
    }

    /* Registrar el nuevo identificador. */
    ambito->nombres[ambito->total++] = nombre;

    return 1;
}

/* Buscar un identificador jerarquicamente. */
const char *buscar(const Ambito *ambito,
                   const char *nombre) {

    /* Validar el nombre recibido. */
    if (nombre == NULL ||
        nombre[0] == '\0') {

        return NULL;
    }

    /* Recorrer los ambitos hasta la raiz. */
    for (; ambito != NULL;
         ambito = ambito->padre) {

        int i;

        /* Buscar dentro del ambito actual. */
        for (i = 0; i < ambito->total; i++) {

            if (ambito->nombres[i] != NULL &&
                strcmp(ambito->nombres[i],
                       nombre) == 0) {

                return ambito->nombre;
            }
        }
    }

    /* Identificador no encontrado. */
    return NULL;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Búsqueda jerárquica de identificadores

### Salida del harness
```text
=== AUDITORIA SESION 13 - Pila de ambitos y busqueda jerarquica ===
Caso                               esperado:              obtenido:              resultado
[ 1] declarar(&g, "x")                  esperado: 1            obtenido: 1            OK
[ 2] buscar en el mismo ambito          esperado: global       obtenido: global       OK
[ 3] buscar subiendo al padre           esperado: global       obtenido: global       OK
[ 4] shadowing en el hijo               esperado: bloque       obtenido: bloque       OK
[ 5] tres niveles hasta la raiz         esperado: raiz         obtenido: raiz         OK
[ 6] nombre no declarado                esperado: (nulo)       obtenido: (nulo)       OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion13.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
