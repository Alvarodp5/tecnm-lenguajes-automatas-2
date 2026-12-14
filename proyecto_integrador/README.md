# Proyecto Integrador - Lenguajito

## Datos generales

- Estudiante: Álvaro Dzib
- Matrícula: Pendiente
- Materia: Lenguajes y Autómatas II
- Docente: MCC. Iván Márquez Larios
- Track: C
- Entrega: Hito 1

## Descripción

Compilador modular desarrollado en C11 para el lenguaje
Lenguajito, mediante análisis descendente recursivo.

## Qué funciona

- Análisis léxico y generación de tokens.
- Construcción e impresión del AST.
- Precedencia de operadores.
- Declaraciones y asignaciones.
- Diagnósticos S01, E01 y E02.
- Tabla de símbolos inicial.
- Pruebas oficiales del Hito 1: 4/4.

## Qué falta

- Completar la semántica de estructuras de control.
- Recuperación de múltiples errores sintácticos.
- Diagnóstico E04.
- Ejecución de programas.
- Generación y optimización de TAC.
- Generación de ensamblador y binario ELF.

## Compilación

    make clean
    make
    make test-hito1

## Demostración

    ./lenguajito tests/hito1/01_expresion.lj --tokens
    ./lenguajito tests/hito1/01_expresion.lj --ast
    ./lenguajito tests/hito1/04_invalida.lj --check

## Documentación

- docs/gramatica.md
- docs/guia-proyecto.md
- docs/avances.md
- docs/entrega_hito1.md
- docs/bitacora_creo_hito1.md

## Participación

El reparto de actividades deberá ser confirmado por
los integrantes del equipo.

Se utilizó IA como apoyo para desarrollar y revisar
la implementación. Su uso se registra en la bitácora.


## Hito 2 - Entrega verificada

- Estudiante: Alvaro Dzib Poot
- Matricula: 24531397
- Track: C

### Funcionalidades

- Tabla de simbolos.
- Ambitos anidados y sombreado.
- Condicionales y ciclos.
- Interprete mediante --run.
- Diagnosticos E01, E02, E04 y S01.

### Resultados

| Evaluacion | Resultado |
|---|---|
| Hito 1 | 4/4 |
| Hito 2 | 14/14 |
| Pruebas propias | 12/12 |
| Total | 30/30 |

### Comandos de verificacion

    make
    make test-hito1
    make test-hito2
    python3 pruebas_propias/hito2/run.py

### Documentacion

- [Entrega Hito 2](docs/entrega_hito2.md)
- [Bitacora C-R-E-O](docs/bitacora_creo_hito2.md)

Etiqueta prevista: v0.2-hito2
