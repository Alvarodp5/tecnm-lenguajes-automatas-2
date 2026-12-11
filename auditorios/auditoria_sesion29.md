# Bitácora de Requerimientos y Auditoría IA — Sesión 29
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Optimización: Dead Code Elimination  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Alvaro Dzib Poot  
**Matrícula:**  24531397 
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Detección de código inalcanzable  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad identificada durante el análisis de la implementación manual fue determinar cuáles instrucciones del código de tres direcciones pueden ejecutarse y cuáles deben eliminarse debido a que se encuentran después de un salto incondicional GOTO o una instrucción RETURN.

Fue necesario comprender que, después de encontrar alguna de estas instrucciones, el flujo de ejecución cambia o finaliza, provocando que las instrucciones posteriores sean inalcanzables hasta encontrar una nueva etiqueta.

Otro problema importante fue compactar el arreglo original sin utilizar memoria dinámica ni modificar el orden de las instrucciones que deben conservarse.

Para resolver este problema, se plantea utilizar dos índices independientes: uno para recorrer las instrucciones originales y otro para almacenar únicamente las instrucciones alcanzables.

También se utiliza una variable de control que permite identificar cuándo el recorrido se encuentra dentro de una sección de código muerto.

Esta práctica permite comprender cómo un compilador puede eliminar instrucciones innecesarias, reducir el tamaño del código intermedio y facilitar su posterior traducción a lenguaje ensamblador.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Análisis de flujo tras retornos y gotos |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un modulo de optimizacion
de codigo intermedio para un compilador,
utilizando lenguaje C, GCC y Google Colab.

Necesito implementar una tecnica denominada
Dead Code Elimination, encargada de eliminar
instrucciones TAC que nunca seran ejecutadas.

Rol:
Actua como ingeniero de software especializado
en compiladores, optimizacion de codigo,
analisis de flujo de control y seguridad
de memoria.

Especificacion:
Respeta el contrato de api_sesion29.h.

Implementa la siguiente funcion:

int eliminar_muerto(char lineas[][64], int n);

La funcion debe:

1. Validar el puntero del arreglo.
2. Verificar la cantidad de instrucciones.
3. Recorrer las instrucciones TAC.
4. Identificar las instrucciones GOTO.
5. Identificar las instrucciones RETURN.
6. Conservar las instrucciones GOTO y RETURN.
7. Descartar las instrucciones posteriores
   hasta encontrar una nueva etiqueta.
8. Reconocer etiquetas terminadas en dos puntos.
9. Conservar todas las etiquetas segun el contrato.
10. Restablecer el flujo al encontrar una etiqueta.
11. Compactar las instrucciones en el mismo arreglo.
12. Mantener el orden original de las instrucciones.
13. Evitar accesos fuera de los limites.
14. Retornar el nuevo numero de instrucciones.
15. Retornar cero cuando la lista este vacia.
16. Evitar confundir GOTO y RETURN con otros nombres.

Ejemplo de entrada:

_t0 = 1
GOTO L1
_t1 = 2
L1:
_t2 = 3

Salida esperada:

_t0 = 1
GOTO L1
L1:
_t2 = 3

Nuevo numero de instrucciones: 4.

Salida:
Entrega unicamente codigo modular en C
y su analisis de complejidad.

No incluyas la funcion main().
No utilices memoria dinamica.
No utilices bibliotecas externas.
Respeta las firmas originales del contrato.

El codigo debe compilar mediante GCC
con -Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion29.h"
#include <string.h>
#include <ctype.h>

/* Identificar una instruccion por su palabra clave. */
static int es_instruccion(const char *linea,
                          const char *palabra) {

    size_t longitud = strlen(palabra);

    if (strncmp(linea, palabra, longitud) != 0)
        return 0;

    return linea[longitud] == '\0' ||
           isspace((unsigned char)linea[longitud]);
}

/* Identificar una etiqueta terminada en dos puntos. */
static int es_etiqueta(const char *linea) {

    size_t longitud = strlen(linea);

    return longitud > 0 &&
           linea[longitud - 1] == ':';
}

/* Eliminar instrucciones inalcanzables. */
int eliminar_muerto(char lineas[][64], int n) {

    if (lineas == NULL || n <= 0)
        return 0;

    int escritura = 0;
    int codigo_muerto = 0;

    for (int lectura = 0; lectura < n; lectura++) {

        /* Una etiqueta restablece el flujo. */
        if (es_etiqueta(lineas[lectura])) {

            codigo_muerto = 0;
        }

        /* Descartar instrucciones inalcanzables. */
        if (codigo_muerto)
            continue;

        /* Compactar el arreglo original. */
        if (escritura != lectura) {

            memmove(lineas[escritura],
                    lineas[lectura], 64);
        }

        /* Detectar cambios incondicionales de flujo. */
        if (es_instruccion(lineas[escritura], "GOTO") ||
            es_instruccion(lineas[escritura], "RETURN")) {

            codigo_muerto = 1;
        }

        escritura++;
    }

    /* Retornar el nuevo numero de instrucciones. */
    return escritura;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Eliminación de bloques inalcanzables

### Salida del harness
```text
=== AUDITORIA SESION 29 - Eliminacion de codigo inalcanzable ===
Caso                               esperado:              obtenido:              resultado
[ 1] tras GOTO: nuevo tamano            esperado: 4            obtenido: 4            OK
[ 2] tras GOTO: etiqueta viva           esperado: L1:          obtenido: L1:          OK
[ 3] tras RETURN: nuevo tamano          esperado: 4            obtenido: 4            OK
[ 4] tras RETURN: etiqueta viva         esperado: L5:          obtenido: L5:          OK
[ 5] sin codigo muerto                  esperado: 3            obtenido: 3            OK
[ 6] lista vacia                        esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion29.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
