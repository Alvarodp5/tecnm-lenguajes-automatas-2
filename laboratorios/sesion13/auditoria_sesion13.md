# Auditoría - Sesión 13

## Objetivo
Implementar una pila de ámbitos enlazados para declarar y buscar identificadores respetando el alcance global y local.

## Fase 1: El Artesano
Se implementaron manualmente las funciones declarar() y buscar().

Resultado: 6/6 pruebas superadas.

## Fase 2: El Científico
Se realizó una segunda implementación con apoyo de IA, respetando el contrato api_sesion13.h.

Resultado: 6/6 pruebas superadas.

## Fase 3: El Auditor

| Caso | Resultado |
|---|---|
| Declarar variable x | OK |
| Buscar en el mismo ámbito | OK |
| Buscar subiendo al padre | OK |
| Shadowing en el hijo | OK |
| Tres niveles hasta la raíz | OK |
| Nombre no declarado | OK |

## Reporte crítico
Un caso adicional que no aparece en las pruebas del harness es encontrar un identificador cuando el campo nombre del ámbito es NULL. La implementación no valida ese campo antes de devolverlo. Esto se detectó al revisar el código y analizar un posible caso límite.

## Conclusión
Las dos implementaciones superaron las seis pruebas del auditor. Se comprobó la declaración de identificadores, la búsqueda jerárquica y el ocultamiento de variables entre ámbitos.
