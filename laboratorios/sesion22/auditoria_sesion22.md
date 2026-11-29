# Auditoría - Sesión 22

## Objetivo
Implementar un traductor de AST a código de tres direcciones (TAC).

## Fase 1: El Artesano
Se implementó el recorrido postorden para generar instrucciones TAC.

## Fase 2: El Científico
Se realizó una segunda implementación con apoyo de IA.

## Fase 3: El Auditor
Se verificaron los siguientes casos:

| Caso | Resultado |
|---|---|
| a + b * c | OK |
| Segunda línea TAC | OK |
| (a + b) * c | OK |
| x * (y - z) + w | OK |
| Hoja sin operaciones | OK |
| (a + b) * (c - d) | OK |

## Reporte crítico
Se debe verificar el límite máximo de líneas y el manejo de árboles nulos. Una implementación que no controle estos casos puede acceder a posiciones fuera del arreglo. La validación evita escribir cuando se alcanza el límite.

## Conclusión
Las implementaciones generan instrucciones TAC mediante recorrido postorden, respetando la precedencia de las operaciones y utilizando temporales consecutivos.
