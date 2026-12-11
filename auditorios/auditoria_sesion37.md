# Bitácora de Requerimientos y Auditoría IA — Sesión 37
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Integración de Pipeline del Compilador  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot 
**Matrícula:** 24531397 
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Conexión de Frontend, TAC y Backend  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad durante el desarrollo manual fue comprender cómo integrar los conocimientos adquiridos en las sesiones anteriores para generar una función completa en lenguaje ensamblador x86-64.

Fue necesario identificar el orden correcto de las instrucciones, comenzando con la sección .text, la declaración del símbolo global mediante .globl, la etiqueta de la función, el prólogo, el cuerpo y finalmente el epílogo.

Otro problema importante fue determinar la cantidad de memoria necesaria para almacenar todas las instrucciones generadas dentro de una cadena de caracteres.

Si el buffer proporcionado no cuenta con suficiente espacio, se podrían producir escrituras fuera de los límites o instrucciones incompletas que el ensamblador no podría interpretar correctamente.

Para resolver esta situación, en la implementación manual se utilizó la función snprintf() para calcular previamente la cantidad de caracteres necesarios antes de escribir el código ensamblador.

También se incorporaron validaciones para detectar punteros nulos, capacidades negativas y espacios de almacenamiento insuficientes.

Una dificultad adicional fue utilizar correctamente los símbolos de porcentaje de los registros del procesador, debido a que dentro de una cadena de formato de C es necesario escribir %%rax para obtener %rax.

Finalmente, esta práctica permitió comprender cómo el backend de un compilador transforma una representación de una función en instrucciones ensamblador, respetando las convenciones de llamada y las restricciones de memoria.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Flujo modular completo sin fisuras |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:

Estoy desarrollando el backend de un compilador
denominado Lenguajito utilizando lenguaje C,
GCC y Google Colab.

Necesito integrar los conocimientos adquiridos
sobre generacion de codigo intermedio TAC,
registros, marco de pila y lenguaje ensamblador.

El objetivo es generar una funcion completa
en ensamblador x86-64 utilizando sintaxis AT&T.

Rol:

Actua como ingeniero de software especializado
en compiladores, administracion de memoria,
generacion de ensamblador y arquitectura x86-64.

Especificacion:

Respeta el contrato definido en api_sesion37.h.

Implementa la siguiente funcion:

int emitir_funcion(const char *nombre,
                   int retorno,
                   char *salida,
                   int cap);

La funcion debe:

1. Recibir el nombre de una funcion y el valor
   entero que debe retornar.

2. Generar una funcion completa que incluya:

   .text
   .globl nombre
   nombre:
   pushq %rbp
   movq %rsp, %rbp
   movq $retorno, %rax
   leave
   ret

3. Colocar cada instruccion en una linea
   independiente terminada con un salto de linea.

4. Utilizar una cadena de formato constante
   para almacenar la estructura del ensamblador.

5. Utilizar correctamente los simbolos de
   porcentaje dentro de snprintf().

6. Validar que nombre y salida no sean NULL.

7. Validar que la capacidad sea mayor que cero.

8. Calcular previamente la cantidad de caracteres
   necesarios utilizando snprintf().

9. Considerar el caracter nulo de terminacion.

10. Retornar -1 cuando el buffer no tenga
    suficiente capacidad.

11. Utilizar un buffer temporal mediante malloc()
    para evitar modificar parcialmente la salida.

12. Validar que la asignacion de memoria
    se haya realizado correctamente.

13. Comprobar que la cantidad de caracteres
    escritos coincida con la cantidad calculada.

14. Copiar el resultado al buffer de salida
    solamente cuando la generacion sea exitosa.

15. Liberar la memoria temporal mediante free().

16. Retornar 0 cuando la funcion se genere
    correctamente.

17. Retornar -1 cuando ocurra un error.

Ejemplo:

emitir_funcion("main", 7, salida, 512);

Resultado esperado:

.text
.globl main
main:
pushq %rbp
movq %rsp, %rbp
movq $7, %rax
leave
ret

Output:

Entrega solamente codigo modular en lenguaje C
y su analisis de complejidad.

No incluyas la funcion main().
No modifiques las firmas oficiales.
Utiliza bibliotecas estandar.

El codigo debe compilar correctamente con:

-std=c11 -Wall -Wextra -Werror

Explica la complejidad temporal y espacial
en funcion de la longitud del codigo generado.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion37.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Estructura de la funcion ensamblador. */
static const char formato_asm[] =
    ".text\n"
    ".globl %s\n"
    "%s:\n"
    "pushq %%rbp\n"
    "movq %%rsp, %%rbp\n"
    "movq $%d, %%rax\n"
    "leave\n"
    "ret\n";

/* Generar una funcion completa en ensamblador. */
int emitir_funcion(const char *nombre, int retorno,
                   char *salida, int cap) {

    /* Validar los parametros recibidos. */
    if (nombre == NULL || salida == NULL || cap <= 0)
        return -1;

    /* Calcular la cantidad de caracteres necesarios. */
    int necesarios = snprintf(NULL, 0, formato_asm,
                              nombre, nombre, retorno);

    /* Comprobar la capacidad del buffer. */
    if (necesarios < 0 || necesarios >= cap)
        return -1;

    /* Reservar memoria temporal. */
    size_t tamano = (size_t)necesarios + 1;

    char *temporal = malloc(tamano);

    if (temporal == NULL)
        return -1;

    /* Generar el codigo ensamblador. */
    int escritos = snprintf(temporal, tamano,
                            formato_asm,
                            nombre, nombre, retorno);

    /* Verificar que la escritura sea correcta. */
    if (escritos != necesarios) {

        free(temporal);

        return -1;
    }

    /* Copiar el resultado al buffer de salida. */
    memcpy(salida, temporal, tamano);

    /* Liberar la memoria utilizada. */
    free(temporal);

    return 0;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Compilación de código fuente a ASM

### Salida del harness
```text
=== AUDITORIA SESION 37 - Conexion de Frontend, TAC y Backend ===
Caso                               esperado:              obtenido:              resultado
[ 1] emitir_funcion("main", 7)          esperado: 0            obtenido: 0            OK
[ 2] salida .globl main                 esperado: 1            obtenido: 1            OK
[ 3] salida pushq %rbp                  esperado: 1            obtenido: 1            OK
[ 4] salida movq $7, %rax               esperado: 1            obtenido: 1            OK
[ 5] emitir_funcion(NULL)               esperado: -1           obtenido: -1           OK
[ 6] buffer de 16 bytes                 esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion37.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
