# Bitácora de Requerimientos y Auditoría IA — Sesión 34
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Marco de Pila y Prólogo/Epílogo  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot 
**Matrícula:** 24531397  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Configuración de punteros RBP y RSP  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue comprender cómo se organiza la memoria de pila cuando se ejecuta una función en la arquitectura x86-64.

Fue necesario identificar la diferencia entre los registros RBP y RSP, debido a que ambos participan en la administración del marco de pila, pero cumplen funciones diferentes.

Otro problema importante fue calcular correctamente la cantidad de memoria que debe reservarse para las variables locales y los registros que deben preservarse durante la ejecución de una función.

La convención de llamada ABI System V establece que la pila debe encontrarse alineada a 16 bytes antes de realizar una llamada a otra función. Por esta razón, no siempre es suficiente reservar únicamente los bytes correspondientes a las variables locales.

Para resolver esta situación, se utilizaron operaciones aritméticas y el operador módulo para calcular los bytes adicionales necesarios para mantener la alineación.

También se consideró el riesgo de desbordamiento aritmético al trabajar con cantidades grandes de memoria. Se utilizaron variables de tipo long long y una validación mediante INT_MAX antes de devolver el resultado.

Finalmente, se implementó una función que devuelve la secuencia compacta leave; ret, utilizada para finalizar una función con un marco de pila convencional.

Esta práctica permitió comprender la importancia de construir y destruir correctamente el espacio de trabajo de una función sin alterar el funcionamiento del programa que realizó la llamada.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Convención de llamada ABI System V |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:

Estoy desarrollando el backend de un compilador
denominado Lenguajito utilizando lenguaje C,
GCC y Google Colab.

Necesito implementar un mecanismo que calcule
el espacio necesario para el marco de pila
de una funcion en arquitectura x86-64.

Rol:

Actua como ingeniero de software especializado
en compiladores, lenguaje ensamblador,
administracion de memoria y convenciones
de llamada ABI System V.

Especificacion:

Respeta el contrato definido en api_sesion34.h.

Implementa las siguientes funciones:

int marco_alineado(int locales, int callee_saved);

const char *epilogo(void);

La funcion marco_alineado debe:

1. Recibir la cantidad de bytes necesarios
   para las variables locales.

2. Recibir la cantidad de registros
   callee-saved previamente almacenados.

3. Considerar ocho bytes por cada registro
   preservado.

4. Calcular el espacio minimo adicional
   necesario para mantener la pila alineada
   a 16 bytes.

5. Retornar -1 cuando locales o callee_saved
   sean negativos.

6. Utilizar long long para evitar
   desbordamientos en los calculos intermedios.

7. Verificar que el resultado no supere INT_MAX.

8. Utilizar una funcion auxiliar para realizar
   la alineacion de memoria.

La funcion epilogo debe:

1. Retornar exactamente la cadena "leave; ret".
2. No utilizar memoria dinamica.
3. No imprimir informacion adicional.
4. Respetar la firma del contrato.

Ejemplos:

marco_alineado(0, 0)  -> 0
marco_alineado(8, 0)  -> 16
marco_alineado(24, 0) -> 32
marco_alineado(8, 1)  -> 8
marco_alineado(-1, 0) -> -1

epilogo() -> "leave; ret"

Output:

Entrega solamente codigo modular en lenguaje C
y su analisis de complejidad.

No incluyas la funcion main().
No modifiques las firmas oficiales.
Utiliza bibliotecas estandar.

El codigo debe compilar correctamente con:

-std=c11 -Wall -Wextra -Werror
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion34.h"
#include <limits.h>

/* Alinear la cantidad de bytes a un multiplo de 16. */
static long long alinear_16(long long bytes) {

    return ((bytes + 15) / 16) * 16;
}

/* Calcular el espacio necesario del marco de pila. */
int marco_alineado(int locales, int callee_saved) {

    if (locales < 0 || callee_saved < 0)
        return -1;

    long long guardados = 8LL * callee_saved;

    long long total = locales + guardados;

    long long alineado = alinear_16(total);

    long long marco = alineado - guardados;

    if (marco > INT_MAX)
        return -1;

    return (int)marco;
}

/* Retornar la secuencia compacta del epilogo. */
const char *epilogo(void) {

    return "leave; ret";
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Preservación de registros Callee-Saved

### Salida del harness
```text
=== AUDITORIA SESION 34 - Configuracion de punteros RBP y RSP ===
Caso                               esperado:              obtenido:              resultado
[ 1] marco_alineado(0, 0)               esperado: 0            obtenido: 0            OK
[ 2] marco_alineado(8, 0)               esperado: 16           obtenido: 16           OK
[ 3] marco_alineado(24, 0)              esperado: 32           obtenido: 32           OK
[ 4] marco_alineado(8, 1)               esperado: 8            obtenido: 8            OK
[ 5] marco_alineado(-1, 0)              esperado: -1           obtenido: -1           OK
[ 6] epilogo()                          esperado: leave; ret   obtenido: leave; ret   OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion34.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
