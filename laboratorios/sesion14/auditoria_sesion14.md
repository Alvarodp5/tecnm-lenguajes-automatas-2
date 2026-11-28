# Auditoría - Sesión 14

## Objetivo
Implementar la declaración y uso de variables.

## Fase 1: El Artesano
Se implementaron las funciones declarar() y usar().

Resultado: 6/6 pruebas superadas.

## Fase 2: El Científico
Se realizó una segunda implementación con apoyo de IA.

Resultado: 6/6 pruebas superadas.

## Fase 3: El Auditor

| Caso | Resultado |
|---|---|
| Usar sin declarar | OK |
| Usar después de declarar | OK |
| Redeclarar el mismo nombre | OK |
| Total tras redeclarar | OK |
| Prefijo no es el mismo nombre | OK |
| Declarar nombre vacío | OK |

## Reporte crítico
Se verificó que la implementación también debe controlar los valores NULL y los nombres vacíos. Estos casos pueden provocar errores si no se validan antes de buscar o insertar una variable.

## Conclusión
Las dos implementaciones superaron las seis pruebas del auditor.
Se comprobó la declaración previa, la búsqueda exacta y el rechazo de nombres repetidos.
