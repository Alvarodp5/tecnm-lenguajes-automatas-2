# Bitácora de Requerimientos y Auditoría IA — Sesión 11
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Arquitectura de la Tabla de Símbolos  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot 
**Matrícula:** 24531397 
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Tabla Hash con encadenamiento  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue implementar una tabla de símbolos utilizando una función de dispersión hash y listas enlazadas para almacenar los identificadores de un programa.

Fue necesario comprender cómo transformar el nombre de una variable en un valor numérico mediante el algoritmo DJB2, para posteriormente determinar la posición correspondiente dentro de la tabla.

Otro problema importante fue el manejo de colisiones, debido a que dos identificadores diferentes pueden generar el mismo índice dentro de la tabla. Para solucionar este problema se utilizó el encadenamiento mediante punteros, permitiendo almacenar varios símbolos dentro de una misma cubeta sin sobrescribir la información existente.

También fue necesario controlar la memoria dinámica mediante malloc(), verificar que la reserva de memoria fuera exitosa y evitar nombres duplicados dentro de la tabla.

Se incorporaron validaciones para impedir que los nombres superaran la capacidad del arreglo de caracteres, así como para detectar punteros NULL y tablas con cero cubetas.

Esta práctica permitió comprender cómo un compilador almacena información relacionada con las variables, sus tipos y sus desplazamientos de memoria durante el análisis semántico.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Función de dispersión y colisiones O(1) |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando una tabla de símbolos
para un compilador en lenguaje C,
utilizando Google Colab y GCC.

La tabla debe almacenar identificadores,
tipos de datos y desplazamientos de memoria.

Rol:
Actúa como ingeniero de software especializado
en sistemas, compiladores, tablas hash,
listas enlazadas y administración de memoria.

Especificación:
Implementa las siguientes funciones,
respetando el contrato api_sesion11.h:

unsigned int hash_djb2(const char *clave);

int insertar_simbolo(Simbolo *tabla[],
                     unsigned int cubetas,
                     const char *nombre,
                     int tipo,
                     int offset);

Utiliza la estructura Simbolo definida
en el archivo de cabecera.

La función hash_djb2() debe iniciar
con el valor 5381 y aplicar la fórmula:

hash = hash * 33 + caracter;

Procesa todos los caracteres de la clave.

Para una cadena vacía devuelve 5381.

La función insertar_simbolo() debe:

1. Validar que la tabla no sea NULL.

2. Validar que el nombre no sea NULL.

3. Rechazar tablas con cero cubetas.

4. Verificar que el nombre pueda almacenarse
   dentro del arreglo de 16 caracteres,
   incluyendo el terminador nulo.

5. Buscar nombres duplicados en toda la tabla.

6. Calcular el índice mediante:

   hash_djb2(nombre) % cubetas

7. Reservar memoria mediante malloc().

8. Verificar que la reserva sea exitosa.

9. Almacenar el nombre, tipo y offset.

10. Resolver las colisiones mediante
    listas simplemente enlazadas.

11. Conservar los símbolos previamente
    almacenados dentro de cada cubeta.

Utiliza los siguientes valores de retorno:

1: Símbolo insertado correctamente.
0: El símbolo ya existe.
-1: Argumentos inválidos o error de memoria.

No sobrescribas símbolos existentes.

Evita escrituras fuera de los límites
del arreglo nombre.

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
/* ia_sesion11_c.c - Fase 2: El Cientifico */

#include "api_sesion11.h"
#include <stdlib.h>
#include <string.h>

/* Funcion de dispersion DJB2. */
unsigned int hash_djb2(const char *clave) {

    unsigned int hash = 5381;

    if (clave == NULL) {
        return hash;
    }

    while (*clave != '\0') {

        hash = ((hash << 5) + hash)
               + (unsigned char)*clave;

        clave++;
    }

    return hash;
}

/* Insertar un simbolo en la tabla hash. */
int insertar_simbolo(Simbolo *tabla[],
                     unsigned int cubetas,
                     const char *nombre,
                     int tipo,
                     int offset) {

    /* Validar argumentos. */
    if (tabla == NULL ||
        nombre == NULL ||
        cubetas == 0) {

        return -1;
    }

    /* Verificar la longitud del nombre. */
    if (strlen(nombre) >=
        sizeof(((Simbolo *)0)->nombre)) {

        return -1;
    }

    /* Buscar simbolos duplicados. */
    for (unsigned int i = 0;
         i < cubetas; i++) {

        Simbolo *actual = tabla[i];

        while (actual != NULL) {

            if (strcmp(actual->nombre,
                       nombre) == 0) {

                return 0;
            }

            actual = actual->sig;
        }
    }

    /* Calcular la cubeta correspondiente. */
    unsigned int indice =
        hash_djb2(nombre) % cubetas;

    /* Reservar memoria para el simbolo. */
    Simbolo *nuevo = malloc(sizeof(Simbolo));

    if (nuevo == NULL) {
        return -1;
    }

    /* Almacenar los atributos del simbolo. */
    strcpy(nuevo->nombre, nombre);

    nuevo->tipo = tipo;
    nuevo->offset = offset;

    /* Resolver colisiones por encadenamiento. */
    nuevo->sig = tabla[indice];

    tabla[indice] = nuevo;

    return 1;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Manejo de claves duplicadas y colisiones

### Salida del harness
```text
=== AUDITORIA SESION 11 - Tabla hash con encadenamiento ===
Caso                               esperado:              obtenido:              resultado
[ 1] hash_djb2("")                      esperado: 5381         obtenido: 5381         OK
[ 2] hash_djb2("abc")                   esperado: 193485963    obtenido: 193485963    OK
[ 3] insertar x dos veces               esperado: 0            obtenido: 0            OK
[ 4] dos claves, una cubeta             esperado: 2            obtenido: 2            OK
[ 5] offset de beta en cadena           esperado: 4            obtenido: 4            OK
[ 6] insertar en tabla NULL             esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion11.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
