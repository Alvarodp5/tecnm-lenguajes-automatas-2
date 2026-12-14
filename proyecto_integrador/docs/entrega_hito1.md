# Entrega del Hito 1

## Compilador Lenguajito

Estudiante: Álvaro Dzib
Matrícula: Pendiente
Materia: Lenguajes y Autómatas II
Docente: MCC. Iván Márquez Larios
Track: C

## Objetivo

Implementar el análisis léxico, sintáctico y la
construcción del árbol de sintaxis abstracta.

## Arquitectura

| Archivo | Función |
|---|---|
| main.c | Interfaz de comandos |
| compilador.c | Integración de módulos |
| lexer.c | Reconocimiento de tokens |
| parser.c | Análisis sintáctico |
| ast.c | Construcción y liberación del AST |
| semantica.c | Tabla de símbolos y diagnósticos |

## Resultados

- Compilación sin errores ni advertencias.
- Pruebas oficiales: 4/4.
- Reconocimiento de tokens y EOF.
- Construcción correcta del AST.
- Diagnósticos iniciales S01, E01 y E02.

## Verificación

    make clean
    make
    make test-hito1

Resultado observado:

    Hito 1: 4/4 pruebas superadas

## Conclusión

La implementación supera las pruebas oficiales del
Hito 1 y establece una arquitectura modular para
continuar con los siguientes hitos.

## Limitaciones

La semántica de flujo de control, el diagnóstico E04,
el intérprete, TAC y ensamblador quedan pendientes.

## Uso de IA

Se utilizó ChatGPT para generar propuestas de código,
revisar la gramática y preparar pruebas.
La auditoría se documenta por separado.
