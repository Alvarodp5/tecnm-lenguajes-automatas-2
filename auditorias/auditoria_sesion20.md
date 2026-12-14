# Bitácora de Requerimientos y Auditoría IA — Sesión 20
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Hito 2: Analizador Semántico y Scopes  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot 
**Matrícula:** 24531397  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Integración de Tabla de Símbolos y AST  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue implementar un mecanismo que permitiera localizar correctamente las variables declaradas dentro de diferentes ámbitos de un programa, respetando la jerarquía existente entre los bloques globales y locales.

Uno de los problemas más importantes fue controlar el ocultamiento de variables, conocido como shadowing. Cuando dos variables tienen el mismo identificador, pero pertenecen a diferentes ámbitos, el compilador debe utilizar la declaración que se encuentre más cerca del bloque actual.

Para resolver este problema, se utilizó una estructura denominada Ambito, que contiene los símbolos declarados y un puntero hacia su ámbito padre. Esto permite recorrer jerárquicamente los diferentes niveles hasta encontrar el identificador solicitado.

Otra dificultad fue contar los símbolos visibles sin contabilizar varias veces aquellos identificadores que aparecen repetidos en diferentes ámbitos. Para solucionar esta situación, se implementó un arreglo auxiliar que almacena los nombres encontrados durante el recorrido.

También fue necesario validar los punteros NULL para evitar accesos inválidos a memoria y establecer valores de retorno que permitieran distinguir entre una búsqueda exitosa, un identificador inexistente y un argumento inválido.

Esta práctica permitió integrar los conocimientos adquiridos durante las sesiones anteriores sobre tablas de símbolos, ámbitos, bloques anidados y análisis semántico, estableciendo una base para la integración del Hito 2 del compilador.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Contrato de Validación Semántica Integral |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando el analizador semántico
de un compilador utilizando lenguaje C,
Google Colab y el compilador GCC.

Necesito implementar un mecanismo que permita
resolver identificadores dentro de ámbitos
globales, locales y bloques anidados.

Rol:
Actúa como ingeniero de software especializado
en compiladores, análisis semántico, tablas
de símbolos y administración de memoria.

Especificación:
Respeta el contrato definido en api_sesion20.h.

#define AMBITO_MAX 8

typedef struct Ambito {
    const char *nombre;
    const char *simbolos[AMBITO_MAX];
    int total;
    struct Ambito *padre;
} Ambito;

Implementa las siguientes funciones:

int profundidad_de(
    const Ambito *actual,
    const char *nombre
);

int contar_visibles(
    const Ambito *actual
);

La función profundidad_de debe:

1. Validar los argumentos recibidos.
2. Devolver -2 si algún argumento es NULL.
3. Iniciar la búsqueda en el ámbito actual.
4. Considerar el ámbito actual como nivel cero.
5. Comparar los identificadores con strcmp().
6. Recorrer los ámbitos padres cuando sea
   necesario.
7. Incrementar la profundidad en cada nivel.
8. Dar prioridad al ámbito más cercano.
9. Respetar el ocultamiento de variables.
10. Devolver -1 si el identificador no existe.

La función contar_visibles debe:

1. Validar el ámbito recibido.
2. Devolver -2 si el ámbito es NULL.
3. Recorrer los ámbitos desde el bloque actual
   hasta el ámbito global.
4. Identificar todos los símbolos visibles.
5. Evitar contabilizar nombres duplicados.
6. Ignorar símbolos con valor NULL.
7. Controlar los límites del arreglo auxiliar.
8. Devolver la cantidad de nombres distintos.

Salida:
Entrega únicamente código modular en C
y su análisis de complejidad.

No incluyas la función main().

Utiliza únicamente bibliotecas estándar.

Respeta las firmas originales del contrato.

El código debe ser compatible con GCC
y las opciones -Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion20.h"
#include <string.h>

/* Buscar la profundidad de un identificador. */
int profundidad_de(const Ambito *actual,
                   const char *nombre) {

    /* Validar los argumentos recibidos. */
    if (actual == NULL || nombre == NULL) {
        return -2;
    }

    int nivel = 0;

    /* Recorrer la cadena de ambitos. */
    while (actual != NULL) {

        /* Buscar dentro del ambito actual. */
        for (int i = 0; i < actual->total; i++) {

            if (actual->simbolos[i] != NULL &&
                strcmp(actual->simbolos[i], nombre) == 0) {

                return nivel;
            }
        }

        /* Avanzar hacia el ambito padre. */
        actual = actual->padre;

        nivel++;
    }

    /* El identificador no existe. */
    return -1;
}

/* Contar los simbolos visibles sin duplicados. */
int contar_visibles(const Ambito *actual) {

    /* Validar el ambito recibido. */
    if (actual == NULL) {
        return -2;
    }

    const char *nombres[AMBITO_MAX * 20];

    int cantidad = 0;

    /* Recorrer todos los ambitos accesibles. */
    while (actual != NULL) {

        for (int i = 0; i < actual->total; i++) {

            const char *nombre = actual->simbolos[i];

            /* Ignorar simbolos invalidos. */
            if (nombre == NULL) {
                continue;
            }

            int existe = 0;

            /* Comprobar si el nombre ya fue registrado. */
            for (int j = 0; j < cantidad; j++) {

                if (strcmp(nombres[j], nombre) == 0) {

                    existe = 1;

                    break;
                }
            }

            /* Registrar solamente nombres diferentes. */
            if (!existe && cantidad < AMBITO_MAX * 20) {

                nombres[cantidad++] = nombre;
            }
        }

        /* Continuar con el ambito padre. */
        actual = actual->padre;
    }

    return cantidad;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Casos complejos de shadowing y ámbito

### Salida del harness
```text
=== AUDITORIA SESION 20 - Resolucion de nombres y visibilidad ===
Caso                               esperado:              obtenido:              resultado
[ 1] nombre en el ambito actual         esperado: 0            obtenido: 0            OK
[ 2] nombre dos niveles arriba          esperado: 2            obtenido: 2            OK
[ 3] shadowing gana el interno          esperado: 0            obtenido: 0            OK
[ 4] nombre no visible                  esperado: -1           obtenido: -1           OK
[ 5] visibles sin repetir               esperado: 3            obtenido: 3            OK
[ 6] ambito NULL                        esperado: -2           obtenido: -2           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion20.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
