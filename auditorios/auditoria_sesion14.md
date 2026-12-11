# Bitácora de Requerimientos y Auditoría IA — Sesión 14
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Declaración vs Uso de Variables  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot
**Matrícula:** 24531397 
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Detección de variables no declaradas  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue implementar un mecanismo que permitiera comprobar si una variable había sido declarada antes de utilizarla dentro de un programa.

Fue necesario construir una tabla de símbolos que almacenara los identificadores registrados y permitiera realizar búsquedas exactas mediante comparaciones de cadenas de caracteres.

Otro problema importante fue detectar la redeclaración de variables, debido a que un identificador no debe registrarse más de una vez dentro de la misma tabla. Para solucionar este problema, se implementó un recorrido que verifica la existencia del nombre antes de realizar una nueva inserción.

También fue necesario diferenciar identificadores similares, como x y xy, evitando que una comparación parcial provocara resultados incorrectos.

Se incorporaron validaciones para detectar punteros NULL, nombres vacíos y tablas que alcanzaron su capacidad máxima de almacenamiento, establecida en 16 identificadores.

Esta práctica permitió comprender cómo un compilador aplica la regla de declaración previa durante el análisis semántico, evitando el uso de variables inexistentes y las declaraciones duplicadas.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Invariante de definición previa |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de análisis
semántico para un compilador en lenguaje C,
utilizando Google Colab y GCC.

El módulo debe administrar una tabla de
símbolos y comprobar que las variables
se declaren antes de utilizarse.

Rol:
Actúa como ingeniero de software especializado
en sistemas, compiladores, análisis semántico,
estructuras de datos y manejo de memoria.

Especificación:
Implementa las siguientes funciones,
respetando el contrato api_sesion14.h:

int declarar(Tabla *tabla,
             const char *nombre);

int usar(const Tabla *tabla,
         const char *nombre);

Utiliza la estructura Tabla definida
en el archivo de cabecera.

La tabla tiene una capacidad máxima
de 16 identificadores, establecida
mediante TABLA_MAX.

La función declarar() debe:

1. Validar que la tabla no sea NULL.

2. Rechazar nombres NULL o vacíos.

3. Recorrer los identificadores
   previamente registrados.

4. Comparar los nombres mediante strcmp().

5. Rechazar identificadores duplicados.

6. Verificar que exista espacio disponible
   antes de insertar un nuevo identificador.

7. Almacenar el nombre en la siguiente
   posición disponible.

8. Incrementar el contador total únicamente
   cuando la declaración sea exitosa.

Utiliza los siguientes valores de retorno:

1: Declaración realizada correctamente.
0: Identificador previamente declarado.
-1: Argumento inválido o tabla llena.

La función usar() debe:

1. Validar que la tabla y el nombre
   recibido no sean NULL.

2. Rechazar nombres vacíos.

3. Buscar el identificador dentro
   de la tabla de símbolos.

4. Realizar comparaciones exactas.

5. Diferenciar identificadores similares,
   como "x" y "xy".

6. Devolver 1 cuando el identificador
   se encuentre previamente declarado.

7. Devolver 0 cuando el identificador
   no exista o los argumentos sean inválidos.

8. No modificar la tabla durante la búsqueda.

Considera que la tabla se recibe
correctamente inicializada y que las
cadenas almacenadas permanecen válidas.

No utilices memoria dinámica ni bibliotecas
externas no estándar.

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
#include "api_sesion14.h"
#include <string.h>
#include <stddef.h>

/* Declarar un nuevo identificador. */
int declarar(Tabla *tabla,
             const char *nombre) {

    /* Validar los argumentos recibidos. */
    if (tabla == NULL ||
        nombre == NULL ||
        nombre[0] == '\0') {

        return -1;
    }

    /* Buscar identificadores duplicados. */
    for (int i = 0; i < tabla->total; i++) {

        if (strcmp(tabla->nombres[i],
                   nombre) == 0) {

            return 0;
        }
    }

    /* Verificar la capacidad de la tabla. */
    if (tabla->total >= TABLA_MAX) {

        return -1;
    }

    /* Registrar el nuevo identificador. */
    tabla->nombres[tabla->total] = nombre;

    tabla->total++;

    return 1;
}

/* Comprobar si una variable fue declarada. */
int usar(const Tabla *tabla,
         const char *nombre) {

    /* Validar los argumentos recibidos. */
    if (tabla == NULL ||
        nombre == NULL ||
        nombre[0] == '\0') {

        return 0;
    }

    /* Buscar el identificador registrado. */
    for (int i = 0; i < tabla->total; i++) {

        if (strcmp(tabla->nombres[i],
                   nombre) == 0) {

            return 1;
        }
    }

    /* Identificador no declarado. */
    return 0;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Uso antes de declarar y redeclaración

### Salida del harness
```text
=== AUDITORIA SESION 14 - Declaracion previa y redeclaracion ===
Caso                               esperado:              obtenido:              resultado
[ 1] usar sin declarar                  esperado: 0            obtenido: 0            OK
[ 2] usar despues de declarar           esperado: 1            obtenido: 1            OK
[ 3] redeclarar el mismo nombre         esperado: 0            obtenido: 0            OK
[ 4] total tras redeclarar              esperado: 1            obtenido: 1            OK
[ 5] prefijo no es el mismo nombre      esperado: 0            obtenido: 0            OK
[ 6] declarar nombre vacio              esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion14.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
