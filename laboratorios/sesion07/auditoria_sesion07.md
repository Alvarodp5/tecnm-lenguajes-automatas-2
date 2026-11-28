# Auditoría - Sesión 07

## Objetivo
Implementar un evaluador recursivo de expresiones
aritméticas y detectar errores de división entre cero.

## Fase 1: El Artesano
Se implementó la función evaluar() manualmente en C.

Resultado: 6/6 pruebas superadas.

## Fase 2: El Científico
Se realizó una segunda implementación con apoyo de IA,
respetando el contrato api_sesion07.h.

Resultado: 6/6 pruebas superadas.

## Fase 3: El Auditor

| Caso | Resultado |
|---|---|
| (2+3)*4 | OK |
| 7/0 | OK |
| 7%0 | OK |
| Árbol NULL | OK |
| 10-2-3 | OK |
| (8/2)+1 | OK |

## Caso límite identificado
La división y el módulo entre cero deben detectarse
antes de realizar la operación.

También se debe comprobar que un nodo NULL no provoque
que el programa se caiga.

## Conclusión
Las dos implementaciones superaron las seis pruebas
del auditor. Se comprobó la evaluación recursiva y
la detección de errores.
