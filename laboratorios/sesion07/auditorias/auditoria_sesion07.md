# Auditoría - Sesión 07

## Objetivo
Implementar un evaluador recursivo de expresiones aritméticas y detectar errores de división entre cero.

## Fase 1: El Artesano
Se implementó manualmente la función evaluar() en C.

Resultado: 6/6 pruebas superadas.

## Fase 2: El Científico
Se realizó una segunda implementación con apoyo de IA, respetando el contrato api_sesion07.h.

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

## Reporte crítico y caso límite
Durante la revisión se comprobó que el nodo NULL debe detectarse antes de intentar acceder a sus campos. También se verificó que la división y el módulo entre cero deben detectarse antes de ejecutar la operación.

En la implementación de IA fue necesario agregar la biblioteca stddef.h para reconocer NULL. El error se detectó al compilar con GCC y se corrigió antes de ejecutar las pruebas.

## Conclusión
Las dos implementaciones superaron las seis pruebas del auditor. Se comprobó la evaluación recursiva, la propagación de errores y la detección de casos límite.
