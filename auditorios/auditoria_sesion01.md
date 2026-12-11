# Bitácora de Requerimientos y Auditoría IA — Sesión 01
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Encuadre, Diagnóstico de Punteros y Metodología IA  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot
**Matrícula:** 24531397 
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Inversión de buffer in-place (char*)  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue invertir los caracteres de una cadena utilizando su mismo espacio de memoria, sin crear arreglos auxiliares. También fue necesario validar los punteros NULL y controlar los índices para evitar accesos fuera de los límites del buffer.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Punteros, O(n) tiempo, O(1) memoria |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando una práctica de manejo
de punteros y administración de memoria
en lenguaje C.

Rol:
Actúa como ingeniero de software especializado
en sistemas y compiladores.

Especificación:
Implementa la función invertir(char *s),
respetando la firma del archivo api_sesion01.h.

Invierte los caracteres de una cadena
directamente en su espacio de memoria original.

Utiliza dos índices, uno al inicio
y otro al final de la cadena.

Intercambia los caracteres mediante
una variable temporal de tipo char.

No utilices malloc ni arreglos auxiliares.

Valida los punteros NULL, cadenas vacías,
cadenas de un carácter y longitudes
pares e impares.

Conserva el carácter de terminación '\0'.

Evita accesos fuera de los límites del buffer.

Garantiza una complejidad temporal O(n)
y una complejidad espacial auxiliar O(1).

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
#include "api_sesion01.h"
#include <string.h>

/* Invertir una cadena en su propia memoria. */
void invertir(char *s) {

    /* Validar el puntero recibido. */
    if (s == NULL) {
        return;
    }

    /* Establecer los indices de la cadena. */
    int inicio = 0;
    int final = (int)strlen(s) - 1;

    char temporal;

    /* Intercambiar los caracteres. */
    while (inicio < final) {

        temporal = s[inicio];

        s[inicio] = s[final];

        s[final] = temporal;

        /* Avanzar hacia el centro. */
        inicio++;
        final--;
    }
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Valores NULL, buffers vacios y longitudes impares

### Salida del harness
```text
=== AUDITORIA SESION 01 - Inversion de buffer in-place ===
Caso                               esperado:              obtenido:              resultado
[ 1] invertir("HOLA")                   esperado: ALOH         obtenido: ALOH         OK
[ 2] invertir("abc")                    esperado: cba          obtenido: cba          OK
[ 3] invertir("")                       esperado:              obtenido:              OK
[ 4] invertir("AB")                     esperado: BA           obtenido: BA           OK
[ 5] invertir("a")                      esperado: a            obtenido: a            OK
[ 6] invertir(NULL)                     esperado: sin crash    obtenido: sin crash    OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion01.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
