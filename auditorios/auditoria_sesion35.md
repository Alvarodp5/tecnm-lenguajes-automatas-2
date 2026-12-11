# Bitácora de Requerimientos y Auditoría IA — Sesión 35
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Paso de Argumentos por Registro  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot
**Matrícula:** 24531397
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Mapeo a registros RDI, RSI, RDX, RCX, R8, R9  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue comprender cómo se distribuyen los argumentos de una función entre los registros disponibles de la arquitectura x86-64, respetando la convención de llamada ABI System V.

Fue necesario identificar que los argumentos enteros y los argumentos de punto flotante utilizan diferentes grupos de registros. Los argumentos enteros utilizan seis registros de propósito general, mientras que los flotantes utilizan ocho registros vectoriales.

Otro problema importante fue determinar qué sucede cuando una función recibe una cantidad de argumentos superior a la capacidad de los registros disponibles. En estos casos, los argumentos excedentes deben transferirse mediante la pila.

Para resolver esta situación, en la implementación manual se utilizaron estructuras switch, las cuales permiten relacionar el índice de cada argumento con su registro correspondiente.

También se incorporaron condiciones para detectar índices negativos, tipos desconocidos y cantidades incorrectas de argumentos.

La función en_pila() permitió calcular por separado los argumentos enteros y flotantes que exceden la capacidad de sus respectivos registros.

Esta práctica permitió comprender que el compilador debe respetar un orden específico para transferir argumentos entre funciones, evitando que los valores sean colocados en registros incorrectos y produzcan resultados inesperados.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Alineación de pila a 16 bytes |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:

Estoy desarrollando el backend de un compilador
denominado Lenguajito utilizando lenguaje C,
GCC y Google Colab.

Necesito implementar un mecanismo para asignar
los argumentos de una funcion a los registros
de la arquitectura x86-64.

La implementacion debe respetar la convencion
de llamada ABI System V.

Rol:

Actua como ingeniero de software especializado
en compiladores, lenguaje ensamblador,
administracion de registros y convenciones ABI.

Especificacion:

Respeta el contrato definido en api_sesion35.h.

Implementa las siguientes funciones:

const char *registro_argumento(int indice, char tipo);

int en_pila(int total, int flotantes);

La funcion registro_argumento debe:

1. Recibir el indice de un argumento y su tipo.

2. Utilizar el caracter 'e' para argumentos
   enteros y punteros.

3. Utilizar el caracter 'f' para argumentos
   de punto flotante.

4. Asignar los argumentos enteros en el orden:

   %rdi, %rsi, %rdx, %rcx, %r8, %r9.

5. Asignar los argumentos flotantes en el orden:

   %xmm0, %xmm1, %xmm2, %xmm3,
   %xmm4, %xmm5, %xmm6, %xmm7.

6. Utilizar indices independientes para cada
   categoria de argumentos.

7. Retornar "pila" cuando el argumento exceda
   la cantidad de registros disponibles.

8. Retornar "ninguno" cuando el indice sea
   negativo o el tipo sea desconocido.

9. Utilizar arreglos constantes para almacenar
   los nombres de los registros.

La funcion en_pila debe:

1. Recibir la cantidad total de argumentos
   y la cantidad de argumentos flotantes.

2. Calcular la cantidad de argumentos enteros
   mediante total - flotantes.

3. Determinar cuantos argumentos enteros
   exceden los seis registros disponibles.

4. Determinar cuantos argumentos flotantes
   exceden los ocho registros disponibles.

5. Retornar la suma de ambos excedentes.

6. Retornar -1 cuando los parametros sean
   negativos o flotantes sea mayor que total.

7. Utilizar una funcion auxiliar para calcular
   los argumentos excedentes.

8. No utilizar memoria dinamica.

Ejemplos:

registro_argumento(0, 'e') -> "%rdi"
registro_argumento(5, 'e') -> "%r9"
registro_argumento(3, 'f') -> "%xmm3"
registro_argumento(6, 'e') -> "pila"

en_pila(8, 0) -> 2
en_pila(7, 3) -> 0

Output:

Entrega solamente codigo modular en lenguaje C
y su analisis de complejidad.

No incluyas la funcion main().
No modifiques las firmas oficiales.
No utilices bibliotecas no estandar.

El codigo debe compilar correctamente con:

-std=c11 -Wall -Wextra -Werror

La complejidad temporal y espacial auxiliar
debe ser O(1).
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion35.h"

/* Registros para argumentos enteros y punteros. */
static const char *const registros_enteros[] = {

    "%rdi", "%rsi", "%rdx",
    "%rcx", "%r8", "%r9"
};

/* Registros para argumentos flotantes. */
static const char *const registros_flotantes[] = {

    "%xmm0", "%xmm1", "%xmm2", "%xmm3",
    "%xmm4", "%xmm5", "%xmm6", "%xmm7"
};

/* Determinar el registro correspondiente. */
const char *registro_argumento(int indice, char tipo) {

    if (indice < 0)
        return "ninguno";

    if (tipo == 'e') {

        return indice < 6
               ? registros_enteros[indice]
               : "pila";
    }

    if (tipo == 'f') {

        return indice < 8
               ? registros_flotantes[indice]
               : "pila";
    }

    return "ninguno";
}

/* Calcular los argumentos excedentes. */
static int excedentes(int cantidad, int capacidad) {

    return cantidad > capacidad
           ? cantidad - capacidad
           : 0;
}

/* Calcular los argumentos enviados a la pila. */
int en_pila(int total, int flotantes) {

    if (total < 0 || flotantes < 0 || flotantes > total)
        return -1;

    int enteros = total - flotantes;

    return excedentes(enteros, 6)
           + excedentes(flotantes, 8);
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Funciones con múltiples parámetros

### Salida del harness
```text
=== AUDITORIA SESION 35 - Mapeo a registros RDI, RSI, RDX, RCX, R8, R9 ===
Caso                               esperado:              obtenido:              resultado
[ 1] registro_argumento(0, 'e')         esperado: %rdi         obtenido: %rdi         OK
[ 2] registro_argumento(5, 'e')         esperado: %r9          obtenido: %r9          OK
[ 3] registro_argumento(3, 'f')         esperado: %xmm3        obtenido: %xmm3        OK
[ 4] registro_argumento(6, 'e')         esperado: pila         obtenido: pila         OK
[ 5] en_pila(8, 0)                      esperado: 2            obtenido: 2            OK
[ 6] en_pila(7, 3)                      esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion35.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
