# Proyecto Integrador - Lenguajito

## Datos generales

- Estudiante: Alvaro Dzib Poot
- Matricula: 24531397
- Materia: Lenguajes y Automatas II
- Docente: MCC. Ivan Marquez Larios
- Track: C

## Descripcion

Compilador modular desarrollado en C11 para Lenguajito.

## Funcionalidades

- Hito 1: analisis lexico, sintactico y AST.
- Hito 2: semantica, ambitos y diagnosticos.
- Hito 3: TAC y optimizacion.
- Hito 4: ensamblador y ejecucion nativa ELF.

## Requisitos

- Linux x86-64 o Ubuntu WSL.
- GCC.
- GNU Assembler.
- Make.
- Python 3.

## Compilacion

    make clean && make

## Pruebas

    make test-hito1
    make test-hito2
    make test-hito3
    make test-hito4
    make test

## Resultados comprobados

| Evaluacion | Resultado |
|---|---|
| Hito 1 | 4/4 |
| Hito 2 | 14/14 |
| Hito 3 | 15/15 |
| Hito 4 | 16/16 |
| General | 20/20 |

## Modos disponibles

    ./lenguajito tests/validos/01_suma.lj --tokens
    ./lenguajito tests/validos/01_suma.lj --ast
    ./lenguajito tests/validos/01_suma.lj --check
    ./lenguajito tests/validos/01_suma.lj --tac
    ./lenguajito tests/validos/01_suma.lj --asm
    ./lenguajito tests/validos/01_suma.lj --run

## Documentacion

- [Entrega Hito 1](docs/entrega_hito1.md)
- [Entrega Hito 2](docs/entrega_hito2.md)
- [Entrega Hito 3](docs/entrega_hito3.md)
- [Entrega Hito 4](docs/entrega_hito4.md)
- [Bitacora Hito 3](docs/bitacora_creo_hito3.md)
- [Bitacora Hito 4](docs/bitacora_creo_hito4.md)
- [Avances](docs/avances.md)
- [Demo final](docs/demo_hito4.md)
- [Evidencias](entrega_hito4/evidencias.txt)

## Etiquetas de entrega

- v0.1-hito1
- v0.2-hito2
- v0.3-hito3
- v1.0-hito4

## Limitaciones

El backend requiere Linux x86-64 y las herramientas
de ensamblado y enlace instaladas.

No se han verificado exhaustivamente todos los
casos extremos de aritmetica.

## Participacion y auditoria

Se utilizo ChatGPT como asistencia tecnica.
La participacion individual y la revision personal
deben confirmarse antes de la demostracion.

La evaluacion final corresponde al docente.

## Pruebas adicionales del Hito 4

    python3 pruebas_propias/hito4/run.py

Resultado comprobado: 7/7 pruebas superadas.

## Evidencias TAC

- [Plegado de constantes](entrega_hito3/01_plegado.tac)
- [Eliminacion de codigo muerto](entrega_hito3/02_codigo_muerto.tac)
