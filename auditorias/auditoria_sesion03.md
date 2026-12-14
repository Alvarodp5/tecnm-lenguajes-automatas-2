# Bitácora de Requerimientos y Auditoría IA — Sesión 03
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Google Colab, Mágicos y Flujo de Entrega  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Cesar Renato Rivero Balam
**Matrícula:** 24531397 
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Manipulación de archivos y llamadas OS  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue controlar la apertura, escritura, lectura y cierre de archivos correctamente. También fue necesario identificar archivos vacíos, rutas inexistentes y contabilizar la última línea de un archivo cuando no termina con un salto de línea.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Salida estándar y códigos de retorno ABI |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando una práctica de
manipulación de archivos en lenguaje C,
utilizando Google Colab y GCC.

Rol:
Actúa como ingeniero de software especializado
en sistemas y compiladores.

Especificación:
Implementa las funciones escribir_texto()
y contar_lineas(), respetando las firmas
del archivo api_sesion03.h.

Utiliza fopen() para abrir los archivos,
fwrite() para escribir y fgetc() para leer.

La función escribir_texto() debe devolver
0 cuando la escritura sea exitosa
y -1 cuando ocurra un error.

La función contar_lineas() debe contar
los saltos de línea existentes.

Si la última línea no termina con '\n',
también debe contabilizarse.

Un archivo vacío debe devolver cero.

Una ruta inexistente o inválida
debe devolver -1.

Valida los punteros NULL y los errores
de lectura, escritura y cierre.

Utiliza fclose() para cerrar todos
los archivos abiertos correctamente.

Evita fugas de recursos y accesos
incorrectos a memoria.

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
#include "api_sesion03.h"
#include <stdio.h>
#include <string.h>

/* Escribir texto en un archivo. */
int escribir_texto(const char *ruta, const char *texto) {

    /* Validar los parametros recibidos. */
    if (ruta == NULL || texto == NULL) {
        return -1;
    }

    /* Abrir el archivo en modo escritura. */
    FILE *archivo = fopen(ruta, "w");

    if (archivo == NULL) {
        return -1;
    }

    /* Escribir el contenido del archivo. */
    size_t longitud = strlen(texto);

    size_t escritos = fwrite(texto, 1, longitud, archivo);

    /* Verificar errores y cerrar el archivo. */
    int error = ferror(archivo);
    int cierre = fclose(archivo);

    if (escritos != longitud || error || cierre != 0) {
        return -1;
    }

    return 0;
}

/* Contar las lineas de un archivo. */
int contar_lineas(const char *ruta) {

    /* Validar la ruta recibida. */
    if (ruta == NULL) {
        return -1;
    }

    /* Abrir el archivo en modo lectura. */
    FILE *archivo = fopen(ruta, "r");

    if (archivo == NULL) {
        return -1;
    }

    int lineas = 0;
    int caracter;
    int ultimo = '\n';
    int hay_caracteres = 0;

    /* Recorrer el archivo caracter por caracter. */
    while ((caracter = fgetc(archivo)) != EOF) {

        hay_caracteres = 1;

        if (caracter == '\n') {
            lineas++;
        }

        ultimo = caracter;
    }

    /* Verificar errores y cerrar el archivo. */
    int error = ferror(archivo);
    int cierre = fclose(archivo);

    if (error || cierre != 0) {
        return -1;
    }

    /* Contar la ultima linea sin salto final. */
    if (hay_caracteres && ultimo != '\n') {
        lineas++;
    }

    return lineas;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Detección de errores de compilación GCC

### Salida del harness
```text
=== AUDITORIA SESION 03 - Archivos: escribir y contar lineas ===
Caso                               esperado:              obtenido:              resultado
[ 1] escribir_texto(...)==0             esperado: 0            obtenido: 0            OK
[ 2] contar_lineas(3 lineas)            esperado: 3            obtenido: 3            OK
[ 3] contar_lineas(sin salto final)     esperado: 2            obtenido: 2            OK
[ 4] contar_lineas(archivo vacio)       esperado: 0            obtenido: 0            OK
[ 5] contar_lineas(inexistente)         esperado: -1           obtenido: -1           OK
[ 6] escribir_texto(ruta invalida)      esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion03.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
