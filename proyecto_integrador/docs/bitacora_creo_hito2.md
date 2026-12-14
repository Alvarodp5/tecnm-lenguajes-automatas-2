# Bitacora de Requerimientos y Auditoria IA

## Hito 2 - Sesion 20

- Estudiante: Alvaro Dzib Poot
- Matricula: 24531397
- Docente: MCC. Ivan Marquez Larios
- Track: C

## 1. Fase del Artesano

El reto tecnico consiste en administrar variables
dentro de bloques anidados, respetando su ambito,
inicializacion y tiempo de vida.

Una dificultad identificada fue determinar si una
variable queda inicializada en todas las rutas
de un condicional.

## 2. Fase del Cientifico

### Contrato C-R-E-O

| Elemento | Definicion |
|---|---|
| Contexto | Compilador Lenguajito en C11 y GCC |
| Rol | Ingeniero de software y compiladores |
| Especificacion | Tabla de simbolos, scopes, diagnosticos e interprete |
| Output | Codigo modular, pruebas y documentacion |

### Prompt estructurado

Contexto: ampliar el compilador existente sin perder
las funcionalidades del Hito 1.

Rol: especialista en compiladores escritos en C.

Especificacion: implementar ambitos anidados,
sombreado, inicializacion, diagnosticos E01, E02,
E04 y S01, condicionales, ciclos y ejecucion.

Output: codigo modular que compile con
-Wall -Wextra -Werror y supere las pruebas oficiales.

## 3. Codigo generado y revisado

Los cambios se encuentran en:

- src/parser.c
- src/parser.h
- src/semantica.c
- src/compilador.c
- src/interprete.c
- src/interprete.h

## 4. Fase del Auditor

Resultados registrados:

    Hito 1: 4/4 pruebas superadas
    Hito 2: 14/14 pruebas superadas
    Pruebas propias Hito 2: 12/12

## 5. Reporte critico

Se corrigio el seguimiento de la inicializacion
de variables en condicionales y ciclos.

Tambien se implemento la recuperacion de errores
sintacticos y se verifico el limite de 20 diagnosticos.

## 6. Registro de asistencia IA

Se utilizo ChatGPT como apoyo para generar cambios,
identificar errores y preparar pruebas adicionales.

Los resultados se comprobaron mediante GCC y los
ejecutores de pruebas.

## 7. Conclusion

Las pruebas ejecutadas fueron satisfactorias.
La revision personal y demostracion del estudiante
deben realizarse antes de la entrega definitiva.
