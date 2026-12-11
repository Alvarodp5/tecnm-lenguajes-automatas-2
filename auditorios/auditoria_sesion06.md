# Bitácora de Requerimientos y Auditoría IA — Sesión 06
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Sistema de Tipos Primitivos  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:**  Alvaro Dzib Poot 
**Matrícula:** 24531397 
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Chequeo de compatibilidad de tipos  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue establecer las reglas de compatibilidad entre los diferentes tipos de datos primitivos, considerando que no todas las asignaciones deben ser aceptadas por un compilador.

Fue necesario distinguir entre el tipo de origen y el tipo de destino, ya que el orden de los parámetros determina si una asignación es válida o incompatible. Por ejemplo, asignar un valor entero a una variable de tipo flotante está permitido por las reglas de esta práctica, mientras que realizar la operación contraria requiere una conversión explícita.

También fue necesario considerar el tipo TIPO_ERROR, el cual debe rechazarse independientemente del tipo con el que se compare. Para representar estas reglas se utilizó una enumeración que establece la jerarquía de los tipos y permite realizar la verificación semántica antes de continuar con las siguientes etapas del compilador.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Matriz de compatibilidad estática |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de análisis
semántico para un compilador en lenguaje C,
utilizando Google Colab y GCC.

Rol:
Actúa como ingeniero de software especializado
en sistemas, compiladores y verificación
semántica de tipos de datos.

Especificación:
Implementa las funciones compatible()
y nombre_tipo(), respetando las firmas
establecidas en api_sesion06.h.

Utiliza la enumeración Tipo, que contiene:

TIPO_ERROR = 0
TIPO_CHAR = 1
TIPO_INT = 2
TIPO_FLOAT = 3

Respeta la siguiente jerarquía:

CHAR < INT < FLOAT

La función compatible() debe recibir
el tipo de destino y el tipo de origen.

Debe devolver 1 cuando la asignación
sea compatible y 0 cuando sea incompatible.

Permite asignaciones entre tipos iguales
y conversiones hacia tipos de mayor rango.

Rechaza las asignaciones hacia tipos
de menor rango, debido a que requieren
una conversión explícita.

TIPO_ERROR nunca debe ser compatible
con ningún otro tipo, incluso consigo mismo.

Valida los valores que estén fuera
de la enumeración establecida.

La función nombre_tipo() debe devolver
el nombre correspondiente:

TIPO_CHAR: "char"
TIPO_INT: "int"
TIPO_FLOAT: "float"
TIPO_ERROR: "error"

Para valores desconocidos debe devolver
la cadena "desconocido".

No utilices memoria dinámica ni variables
globales modificables.

Garantiza una complejidad temporal O(1)
y una complejidad espacial O(1).

Salida:
Entrega únicamente código modular en C
y su análisis de complejidad.

No incluyas la función main().

Respeta las firmas del contrato original
y garantiza que el código pueda compilar
con -Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion06.h"

/* Verificar la compatibilidad entre tipos. */
int compatible(Tipo destino, Tipo origen) {

    /* Validar que ambos tipos sean correctos. */
    if (destino < TIPO_CHAR || destino > TIPO_FLOAT ||
        origen < TIPO_CHAR || origen > TIPO_FLOAT) {

        return 0;
    }

    /* Compatibilidad del tipo CHAR. */
    if (destino == TIPO_CHAR) {

        return origen == TIPO_CHAR;
    }

    /* Compatibilidad del tipo INT. */
    if (destino == TIPO_INT) {

        return origen == TIPO_CHAR ||
               origen == TIPO_INT;
    }

    /* Compatibilidad del tipo FLOAT. */
    if (destino == TIPO_FLOAT) {

        return origen == TIPO_CHAR ||
               origen == TIPO_INT ||
               origen == TIPO_FLOAT;
    }

    /* Rechazar cualquier otro caso. */
    return 0;
}

/* Obtener el nombre de un tipo de dato. */
const char *nombre_tipo(Tipo t) {

    switch (t) {

        case TIPO_ERROR:
            return "error";

        case TIPO_CHAR:
            return "char";

        case TIPO_INT:
            return "int";

        case TIPO_FLOAT:
            return "float";

        default:
            return "desconocido";
    }
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Rechazo de asignaciones incompatibles

### Salida del harness
```text
=== AUDITORIA SESION 06 - Tabla de compatibilidad de tipos ===
Caso                               esperado:              obtenido:              resultado
[ 1] compatible(INT,INT)                esperado: 1            obtenido: 1            OK
[ 2] compatible(FLOAT,INT)              esperado: 1            obtenido: 1            OK
[ 3] compatible(INT,FLOAT)              esperado: 0            obtenido: 0            OK
[ 4] compatible(INT,ERROR)              esperado: 0            obtenido: 0            OK
[ 5] nombre_tipo(INT)                   esperado: int          obtenido: int          OK
[ 6] nombre_tipo(ERROR)                 esperado: error        obtenido: error        OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion06.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
> 

---
**Firma digital:** [Usuario de GitHub]
