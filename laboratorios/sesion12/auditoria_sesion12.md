# Auditoría - Sesión 12

## Objetivo
Calcular el ancho de los tipos y asignar offsets
alineados en los registros de símbolos.

## Fase 1: El Artesano
Se implementaron las funciones ancho_de_tipo()
y asignar_offset() manualmente.

Resultado: 6/6 pruebas superadas.

## Fase 2: El Científico
Se realizó una segunda implementación con apoyo de IA.

Resultado: 6/6 pruebas superadas.

## Fase 3: El Auditor

| Caso | Resultado |
|---|---|
| ancho_de_tipo("int") | OK |
| ancho_de_tipo("double") | OK |
| int en cursor 0 | OK |
| char e int: offset de b | OK |
| double desde cursor 4 | OK |
| registro NULL | OK |

## Conclusión
Las dos implementaciones superaron las seis pruebas.
Se comprobó el cálculo de tamaños y la alineación
de memoria para los diferentes tipos de datos.
