# Auditoría - Sesión 19

## Objetivo
Calcular los offsets de los miembros de una estructura y su tamaño total aplicando alineación y padding.

## Fase 1: El Artesano
Se implementaron manualmente las funciones offset_campo() y tamano_struct().

Resultado: 6/6 pruebas superadas.

## Fase 2: El Científico
Se realizó una segunda implementación con apoyo de IA.

Resultado: 6/6 pruebas superadas.

## Fase 3: El Auditor

| Caso | Resultado |
|---|---|
| struct char e int: b | OK |
| struct de tres campos: c | OK |
| tamaño total con padding | OK |
| double seguido de char | OK |
| miembro inexistente | OK |
| struct sin campos | OK |

## Reporte crítico
Se debe comprobar que cada campo comience en una posición alineada a su tamaño y que el tamaño final incluya padding. También se debe validar el caso de estructuras sin campos y miembros inexistentes.

## Conclusión
Las implementaciones calcularon correctamente los offsets y tamaños de las estructuras en las seis pruebas del auditor.
